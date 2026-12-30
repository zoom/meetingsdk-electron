import { app, protocol, BrowserWindow, ipcMain, shell, desktopCapturer, dialog } from 'electron'
import * as path from 'path'
const { platform } = process
const { ZoomSDK } = require('../lib/zoom_sdk.js');
const isDevelopment = process.env.NODE_ENV !== 'production'
const remote = require('@electron/remote/main')
remote.initialize()

const zoomSdk = ZoomSDK.getInstance();
(app as any).zoomSdk = zoomSdk;
(app as any).platform = platform;
let win: BrowserWindow
let rawDataWindow: BrowserWindow | undefined
const trustedWebContents = new WeakSet<Electron.WebContents>()

function createProtocol () {
  protocol.registerFileProtocol('app', (request, callback) => {
    try {
      const rendererRoot = path.join(__dirname, '../renderer')

      // Strip scheme + query/hash.
      let rel = request.url.startsWith('app://') ? request.url.slice('app://'.length) : request.url
      rel = rel.split(/[?#]/, 1)[0]

      // Normalize possible leading slashes like "./", "/" (support app://./index.html).
      rel = rel.replace(/^(\.\/)+/, '')
      rel = rel.replace(/^\/+/, '')

      // Default document.
      if (!rel) rel = 'index.html'

      const decoded = decodeURIComponent(rel)
      const normalized = path.normalize(decoded)

      // Prevent traversal / absolute paths.
      if (normalized.startsWith('..') || path.isAbsolute(normalized)) {
        callback({ error: -6 }) // FILE_NOT_FOUND
        return
      }

      const rootResolved = path.resolve(rendererRoot)
      const fullPath = path.resolve(rendererRoot, normalized)
      if (fullPath !== rootResolved && !fullPath.startsWith(rootResolved + path.sep)) {
        callback({ error: -6 }) // FILE_NOT_FOUND
        return
      }

      callback({ path: fullPath })
    } catch (error) {
      console.error('Protocol error:', error, 'URL:', request.url)
      callback({ error: -6 }) // FILE_NOT_FOUND
    }
  })
}

let protocolRegistered = false
function ensureProtocol () {
  if (protocolRegistered) return
  createProtocol()
  protocolRegistered = true
}

function parseLocalUrl (value: string): URL | null {
  try {
    const url = new URL(value)
    const isPackagedApp = url.protocol === 'app:' && (url.hostname === '.' || url.hostname === '')
    const isDevServer = isDevelopment && url.protocol === 'http:' && (url.hostname === 'localhost' || url.hostname === '127.0.0.1')
    return isPackagedApp || isDevServer ? url : null
  } catch (_) {
    return null
  }
}

function isSameLocalOrigin (candidateUrl: string, currentUrl: string): boolean {
  const candidate = parseLocalUrl(candidateUrl)
  const current = parseLocalUrl(currentUrl)
  return Boolean(candidate && current && candidate.protocol === current.protocol && candidate.host === current.host)
}

function isRawDataRoute (value: string): boolean {
  return getAppRoute(value) === '/rawdata'
}

function getAppRoute (value: string): string | null {
  const url = parseLocalUrl(value)
  return url ? (url.hash ? url.hash.slice(1) : url.pathname).split(/[?#]/, 1)[0].toLowerCase() : null
}

function isAllowedAppWindow (value: string): boolean {
  const route = getAppRoute(value)
  return route !== null && ['/rawdata', '/meeting/meeting', '/setting/general', '/setting/video'].includes(route)
}

function isTrustedRenderer (event: Electron.IpcMainInvokeEvent | Electron.IpcMainEvent): boolean {
  const frameUrl = event.senderFrame?.url
  return trustedWebContents.has(event.sender) && Boolean(frameUrl) && isSameLocalOrigin(frameUrl as string, event.sender.getURL())
}

function getSecureWebPreferences (rawDataWindow = false): Electron.WebPreferences {
  return {
    nodeIntegration: false,
    contextIsolation: true,
    // shortcut: Rawdata loads a native addon in preload; move it to main to sandbox this window too.
    sandbox: !rawDataWindow,
    preload: path.join(__dirname, rawDataWindow ? 'rawdataPreload.js' : 'preload.js')
  }
}

function secureWindow (browserWindow: BrowserWindow, initialUrl?: string): void {
  const contents = browserWindow.webContents
  trustedWebContents.add(contents)
  remote.enable(contents)
  contents.on('will-navigate', (event, url) => {
    const currentUrl = contents.getURL()
    const isApprovedInitialRoute = Boolean(initialUrl && isSameLocalOrigin(url, initialUrl) && isAllowedAppWindow(url))
    if (!isSameLocalOrigin(url, currentUrl) && !isApprovedInitialRoute) event.preventDefault()
  })
  contents.setWindowOpenHandler(({ url }) => {
    if (!isSameLocalOrigin(url, contents.getURL()) || !isAllowedAppWindow(url)) return { action: 'deny' }
    const rawDataWindow = isRawDataRoute(url)
    const webPreferences = getSecureWebPreferences(rawDataWindow)
    return {
      action: 'allow',
      createWindow: (options) => {
        const childWindow = new BrowserWindow({
          ...options,
          webPreferences: { ...options.webPreferences, ...webPreferences }
        })
        secureWindow(childWindow, url)
        return childWindow.webContents
      }
    }
  })
}

ipcMain.handle('auth-success', (event) => {
  if (!isTrustedRenderer(event)) throw new Error('Untrusted renderer')
  if (!(app as any).zoomSdkModule) {
    (app as any).zoomSdkModule = { Auth: zoomSdk.GetAuth(), Meeting: zoomSdk.GetMeeting(), Setting: zoomSdk.GetSetting() }
  }
})

ipcMain.handle('open-external', async (event, urlInput: unknown) => {
  if (!isTrustedRenderer(event)) throw new Error('Untrusted renderer')
  if (typeof urlInput !== 'string' || urlInput.length > 2048) throw new Error('Invalid external URL')
  let url: URL
  try {
    url = new URL(urlInput)
  } catch (_) {
    throw new Error('Invalid external URL')
  }
  if (url.protocol !== 'https:' || url.username || url.password) throw new Error('Invalid external URL')
  await shell.openExternal(url.href)
})

ipcMain.handle('open-rawdata-window', async (event) => {
  if (!isTrustedRenderer(event)) throw new Error('Untrusted renderer')
  const url = parseLocalUrl(event.sender.getURL())
  if (!url) throw new Error('Invalid app URL')
  url.username = ''
  url.password = ''
  url.pathname = '/'
  url.search = ''
  url.hash = '/rawdata'

  if (rawDataWindow && !rawDataWindow.isDestroyed()) {
    if (rawDataWindow.isMinimized()) rawDataWindow.restore()
    rawDataWindow.focus()
    return
  }

  const childWindow = new BrowserWindow({
    width: 1000,
    height: 900,
    webPreferences: getSecureWebPreferences(true)
  })
  rawDataWindow = childWindow
  secureWindow(childWindow, url.href)
  childWindow.once('closed', () => { rawDataWindow = undefined })
  try {
    await childWindow.loadURL(url.href)
  } catch (error) {
    if (!childWindow.isDestroyed()) childWindow.close()
    throw error
  }
})

ipcMain.on('rawdata-meeting-status', (event, meetingStatus: unknown, result: unknown) => {
  if (!isTrustedRenderer(event) || !Number.isSafeInteger(meetingStatus) || !Number.isSafeInteger(result)) return
  if (rawDataWindow && !rawDataWindow.isDestroyed()) {
    rawDataWindow.webContents.send('rawdata-meeting-status', meetingStatus, result)
  }
})

ipcMain.handle('get-desktop-sources', async (event, options: unknown) => {
  if (!isTrustedRenderer(event)) throw new Error('Untrusted renderer')
  const candidate = options && typeof options === 'object' ? options as Record<string, unknown> : {}
  const sourceTypes = candidate.types
  if (!Array.isArray(sourceTypes) || sourceTypes.length === 0 || sourceTypes.length > 2 || !sourceTypes.every(type => type === 'screen' || type === 'window')) {
    throw new Error('Invalid capture source request')
  }
  const sources = await desktopCapturer.getSources({
    types: sourceTypes as Array<'screen' | 'window'>,
    thumbnailSize: { width: 0, height: 0 }
  })
  return sources.slice(0, 256).map(({ id, name, display_id }) => ({
    id: id.slice(0, 512),
    name: name.slice(0, 512),
    display_id: display_id.slice(0, 128)
  }))
})

ipcMain.handle('show-recording-directory-dialog', async (event) => {
  if (!isTrustedRenderer(event) || getAppRoute(event.sender.getURL()) !== '/setting/recording') {
    throw new Error('Invalid recording directory dialog request')
  }
  const parent = BrowserWindow.fromWebContents(event.sender)
  const result = parent
    ? await dialog.showOpenDialog(parent, { properties: ['openDirectory'] })
    : await dialog.showOpenDialog({ properties: ['openDirectory'] })
  return { canceled: result.canceled, filePaths: result.filePaths }
})

ipcMain.on('close-current-window', (event) => {
  if (!isTrustedRenderer(event) || !isRawDataRoute(event.sender.getURL())) return
  BrowserWindow.fromWebContents(event.sender)?.close()
})

// Scheme must be registered before the app is ready
try {
  protocol.registerSchemesAsPrivileged([{ scheme: 'app', privileges: { secure: true, standard: true } }]) 
} catch (error) {
  console.error('Failed to register app protocol:', error)
  // Consider throwing or handling the error more appropriately
}

if (platform === 'win32') {
  app.disableHardwareAcceleration()
  let gotTheLock = app.requestSingleInstanceLock()
  if (!gotTheLock) {
    app.quit()
  } else {
    app.on('second-instance', (event, commandLine, workingDirectory) => {
      // Someone tried to run a second instance, we should focus our window.
      if (win) {
        if (win.isMinimized()) win.restore()
        win.focus()
      }
    })
  }
}

async function createWindow() {
  win = new BrowserWindow({
    width: 800,
    height: 700,
    minWidth: 600,
    minHeight: 750,
    center: true,
    hasShadow: true,
    webPreferences: getSecureWebPreferences()
  })
  secureWindow(win)
  
  if (isDevelopment) {
    // Load the url of the dev server if in development mode (PORT is set by serve script)
    const port = process.env.PORT || 5273
    await win.loadURL(`http://localhost:${port}`)
    if (!process.env.IS_TEST) win.webContents.openDevTools()
  } else {
    ensureProtocol()
    // Load the index.html when not in development
    win.loadURL('app://./index.html')
  }

  win.on('ready-to-show', () => {
    console.log('ready-to-show')
    win.show()
  })

  win.on('close', () => { 
    let zoomSdkModule = (app as any).zoomSdkModule
    if (zoomSdkModule) {
      zoomSdkModule.Meeting.LeaveMeeting()
    }
  })
}

(global as any).platform = platform

app.on('will-quit', () => {
  zoomSdk.CleanUPSDK();
  app.quit()
})

app.on('activate', () => {
  if (BrowserWindow.getAllWindows().length === 0) createWindow()
})

app.on('ready', async () => {
  if (!isDevelopment) {
    ensureProtocol()
  }
  createWindow()
})

app.on("browser-window-created", (e, win) => {
  win.center()
});

if (isDevelopment) {
  if (process.platform === 'win32') {
    process.on('message', (data) => {
      if (data === 'graceful-exit') {
        app.quit()
      }
    })
  } else {
    process.on('SIGTERM', () => {
      app.quit()
    })
  }
}

type DesktopCaptureSource = { id: string; name: string; display_id: string }

type RemoteDescriptor =
  | { kind: 'path'; path: string[] }
  | { kind: 'handle'; handleId: number; path: string[] }

type SpecialArg = {
  path: Array<string | number>
  kind: 'callback' | 'sdk-reference'
  callbackIndex?: number
  reference?: RemoteDescriptor
}

interface ElectronBridgeApi {
  getAppInfo(): { platform: string; pipeParams: any }
  notifyAuthSuccess(): Promise<void>
  isSdkReady(): boolean
  invokeSdkMethod(path: string[], args: any[], specials: SpecialArg[], callbacks: Function[]): BridgeResult | Promise<BridgeResult>
  invokeHandleMethod(handleId: number, path: string[], args: any[], specials: SpecialArg[], callbacks: Function[]): BridgeResult | Promise<BridgeResult>
  getDesktopSources(options: { types: string[] }): Promise<DesktopCaptureSource[]>
  showRecordingDirectoryDialog(): Promise<any>
  openExternal(url: string): Promise<void>
  openRawDataWindow(): void
  sendRawDataMeetingStatus(meetingStatus: number, result: number): void
  onRawDataMeetingStatus(callback: (meetingStatus: number, result: number) => void): () => void
  closeCurrentWindow(): void
  releaseHandle(handleId: number): void
  setRawDataPipeInitParam(): number
  getRawDataAddon(): BridgeResult
}

interface BridgeResult {
  value: any
  handles: Array<{ path: Array<string | number>; id: number }>
}

declare global {
  interface Window {
    zoomElectronBridge: ElectronBridgeApi
    require: (moduleName: string) => any
  }
}

const remoteProxyDescriptors = new WeakMap<Function, RemoteDescriptor>()
const handleProxyCounts = new Map<number, number>()
const handleFinalizer = new FinalizationRegistry<number>((handleId) => {
  const count = handleProxyCounts.get(handleId)
  if (count === undefined) return
  if (count > 1) {
    handleProxyCounts.set(handleId, count - 1)
    return
  }
  handleProxyCounts.delete(handleId)
  try {
    window.zoomElectronBridge.releaseHandle(handleId)
  } catch (_) {}
})
const unsafeKeys = new Set(['__proto__', 'prototype', 'constructor', 'then'])

function isRemoteProxy(value: unknown): value is Function {
  return typeof value === 'function' && remoteProxyDescriptors.has(value)
}

function remoteFunction(descriptor: RemoteDescriptor): Function {
  const callable = function () {}
  const proxy = new Proxy(callable, {
    get(_target, property) {
      if (property === 'then' || property === 'toJSON' || property === 'prototype') return undefined
      if (typeof property !== 'string' || unsafeKeys.has(property)) return undefined
      return remoteFunction({ ...descriptor, path: [...descriptor.path, property] })
    },
    apply(_target, _thisArg, args) {
      return callBridge(descriptor, args)
    }
  })
  remoteProxyDescriptors.set(proxy, descriptor)
  if (descriptor.kind === 'handle') {
    handleProxyCounts.set(descriptor.handleId, (handleProxyCounts.get(descriptor.handleId) || 0) + 1)
    handleFinalizer.register(proxy, descriptor.handleId)
  }
  return proxy
}

function copyInput(value: any, path: Array<string | number>, specials: SpecialArg[], callbacks: Function[], depth: number): any {
  if (isRemoteProxy(value)) {
    specials.push({ path, kind: 'sdk-reference', reference: remoteProxyDescriptors.get(value) })
    return null
  }
  if (typeof value === 'function') {
    const callbackIndex = callbacks.length
    callbacks.push((...args: any[]) => value(...args.map(restoreBridgeResult)))
    specials.push({ path, kind: 'callback', callbackIndex })
    return null
  }
  if (value === null || typeof value === 'string' || typeof value === 'boolean') return value
  if (typeof value === 'number') return Number.isFinite(value) ? value : null
  if (typeof value === 'bigint') return value.toString()
  if (typeof value === 'undefined') return undefined
  if (depth > 20) throw new Error('SDK argument is too deeply nested')
  if (value instanceof ArrayBuffer || ArrayBuffer.isView(value)) return value
  if (Array.isArray(value)) {
    return value.map((item, index) => copyInput(item, [...path, index], specials, callbacks, depth + 1))
  }
  if (typeof value === 'object') {
    const clone: Record<string, any> = Object.create(null)
    const keys = Object.keys(value)
    for (const key of keys) {
      if (unsafeKeys.has(key)) throw new Error('SDK argument contains a blocked field')
      clone[key] = copyInput(value[key], [...path, key], specials, callbacks, depth + 1)
    }
    return clone
  }
  throw new Error('Unsupported SDK argument')
}

function restoreBridgeResult(result: BridgeResult | any): any {
  if (!result || typeof result !== 'object' || !Array.isArray(result.handles)) return result
  let root = result.value
  for (const handle of result.handles) {
    const proxy = remoteFunction({ kind: 'handle', handleId: handle.id, path: [] })
    if (handle.path.length === 0) {
      root = proxy
      continue
    }
    let parent = root
    for (const segment of handle.path.slice(0, -1)) parent = parent[segment]
    parent[handle.path[handle.path.length - 1]] = proxy
  }
  return root
}

function callBridge(descriptor: RemoteDescriptor, args: any[]): any {
  const specials: SpecialArg[] = []
  const callbacks: Function[] = []
  const copiedArgs = args.map((value, index) => copyInput(value, [index], specials, callbacks, 0))
  let result: BridgeResult | Promise<BridgeResult>
  if (descriptor.kind === 'path') {
    result = window.zoomElectronBridge.invokeSdkMethod(descriptor.path, copiedArgs, specials, callbacks)
  } else {
    result = window.zoomElectronBridge.invokeHandleMethod(descriptor.handleId, descriptor.path, copiedArgs, specials, callbacks)
  }
  return result && typeof (result as Promise<BridgeResult>).then === 'function'
    ? (result as Promise<BridgeResult>).then(restoreBridgeResult)
    : restoreBridgeResult(result)
}

function createRemoteFacade(): any {
  const info = window.zoomElectronBridge.getAppInfo()
  const app = new Proxy({ platform: info.platform }, {
    get(target, property) {
      if (property === 'zoomSdk') return remoteFunction({ kind: 'path', path: ['app', 'zoomSdk'] })
      if (property === 'pipeParams') return window.zoomElectronBridge.getAppInfo().pipeParams
      if (property === 'zoomSdkModule') {
        return window.zoomElectronBridge.isSdkReady()
          ? remoteFunction({ kind: 'path', path: ['app', 'zoomSdkModule'] })
          : undefined
      }
      return typeof property === 'string' ? (target as any)[property] : undefined
    }
  })

  const capturer = {
    getSources: (options: { types: string[] }) => window.zoomElectronBridge.getDesktopSources(options)
  }

  return {
    app,
    getGlobal: (name: string) => {
      if (name !== 'platform') throw new Error('Unsupported global')
      return app.platform
    },
    getCurrentWindow: () => ({ close: () => window.zoomElectronBridge.closeCurrentWindow() }),
    desktopCapturer: capturer,
    dialog: { showOpenDialog: () => window.zoomElectronBridge.showRecordingDirectoryDialog() }
  }
}

function installElectronCompatibility(): void {
  const remote = createRemoteFacade()
  const electron = {
    shell: { openExternal: (url: string) => window.zoomElectronBridge.openExternal(url) }
  }

  Object.defineProperty(window, 'require', {
    configurable: false,
    enumerable: false,
    writable: false,
    value: (moduleName: string) => {
      if (moduleName === '@electron/remote') return remote
      if (moduleName === 'electron') return electron
      if (moduleName === 'zoom-meeting-sdk/rawdata') {
        return { exports: () => restoreBridgeResult(window.zoomElectronBridge.getRawDataAddon()) }
      }
      throw new Error('Unsupported module')
    }
  })
}

installElectronCompatibility()

export {}

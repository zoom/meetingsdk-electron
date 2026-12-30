import { contextBridge, ipcRenderer } from 'electron'

const remote = require('@electron/remote')

type HandleKind = 'sdk' | 'native'
type HandleEntry = { kind: HandleKind; value: any; receiver?: any; methodName?: string }
type PathSegment = string | number
type ResultHandle = { path: PathSegment[]; id: number }
type BridgeResult = { value: any; handles: ResultHandle[] }
type SpecialArg = {
  path: PathSegment[]
  kind: 'callback' | 'sdk-reference'
  callbackIndex?: number
  reference?: { kind: 'path' | 'handle'; path?: string[]; handleId?: number }
}

const remoteHandles = new Map<number, HandleEntry>()
const objectHandleIds = new WeakMap<object, number>()
let nextHandleId = 1

const blockedPropertyNames = new Set(['__proto__', 'prototype', 'constructor', 'then'])
const sdkModules = new Set(['Auth', 'Meeting', 'Setting'])
const sdkNamePattern = /^[A-Za-z][A-Za-z0-9_]{0,127}$/
const nativeMethods = new Set([
  'GetVideoLibuvClientObj',
  'GetShareLibuvClientObj',
  'GetAudioLibuvClientObj',
  'StartVideoClient',
  'StopVideoClient',
  'SetRenderVideoRawDataCB',
  'StartShareClient',
  'StopShareClient',
  'SetRenderShareRawDataCB',
  'StartAudioClient',
  'StopAudioClient',
  'SetRenderAudioRawDataCB'
])
const maxArgumentBytes = 16 * 1024 * 1024
// shortcut: keep pipe paths within POSIX limits; raise only with per-platform path validation.
const maxPipeNameLength = 90
const maxRawDataFrameSize = 3840 * 2160

type ArgumentLimits = { nodes: number; bytes: number }

function isSafePropertyName(value: unknown): value is string {
  return typeof value === 'string' && sdkNamePattern.test(value) && !blockedPropertyNames.has(value)
}

function validateSdkPath(path: unknown, allowRoot = false): string[] {
  if (!Array.isArray(path) || path.length < 2 || path.length > 24 || !path.every(isSafePropertyName)) {
    throw new Error('Invalid SDK operation')
  }

  const isZoomSdk = path[0] === 'app' && path[1] === 'zoomSdk'
  const isSdkModuleRoot = path[0] === 'app' && path[1] === 'zoomSdkModule'
  const isSdkModule = isSdkModuleRoot && sdkModules.has(path[2])
  if (!isZoomSdk && !isSdkModule && !(allowRoot && isSdkModuleRoot && path.length === 2)) throw new Error('Invalid SDK operation')
  if (!allowRoot && ((isZoomSdk && path.length < 3) || (isSdkModule && path.length < 4))) {
    throw new Error('Invalid SDK operation')
  }
  return path
}

function validateHandlePath(path: unknown): string[] {
  if (!Array.isArray(path) || path.length < 1 || path.length > 24 || !path.every(isSafePropertyName)) {
    throw new Error('Invalid SDK operation')
  }
  return path
}

function isRawDataDocument(): boolean {
  try {
    const url = new URL(window.location.href)
    const route = (url.hash ? url.hash.slice(1) : url.pathname).split(/[?#]/, 1)[0].toLowerCase()
    return route === '/rawdata'
  } catch (_) {
    return false
  }
}

function isValidPipeName(value: unknown): value is string {
  return typeof value === 'string' && value.length <= maxPipeNameLength && /^[A-Za-z0-9][A-Za-z0-9_.-]*$/.test(value)
}

function setRawDataPipeInitParam(rawDataAddon: any, serializePipeParams?: (params: any) => Uint8Array): number {
  if (!rawDataAddon || !serializePipeParams) throw new Error('Raw data is available only in its dedicated window')
  const params = remote.app.pipeParams
  if (!params || !isValidPipeName(params.videoPipeName) || !isValidPipeName(params.sharePipeName) || !isValidPipeName(params.audioPipeName) ||
      !Number.isSafeInteger(params.maxReadLength) || params.maxReadLength < 1 || params.maxReadLength > maxRawDataFrameSize) {
    throw new Error('Invalid raw data pipe configuration')
  }

  const result = rawDataAddon.SetPipeClientInitParam(serializePipeParams(params))
  if (!Number.isInteger(result)) throw new Error('Unable to initialize raw data pipes')
  return result
}

function validatePipeNameArguments(args: any[]): void {
  if (args.length !== 1 || !args[0] || typeof args[0] !== 'object' || Array.isArray(args[0])) {
    throw new Error('Invalid pipe configuration')
  }
  const options = args[0]
  const maxReadLength = options.maxReadLength
  if (!isValidPipeName(options.videoPipeName) || !isValidPipeName(options.sharePipeName) || !isValidPipeName(options.audioPipeName) ||
      (maxReadLength !== undefined && maxReadLength !== null && maxReadLength !== 0 &&
       (!Number.isSafeInteger(maxReadLength) || maxReadLength < 1 || maxReadLength > maxRawDataFrameSize))) {
    throw new Error('Invalid pipe configuration')
  }
}

function copySdkArgument(value: any, limits: ArgumentLimits, depth = 0, ancestors = new WeakSet<object>()): any {
  limits.nodes += 1
  if (limits.nodes > 8192 || depth > 20) throw new Error('Invalid SDK arguments')
  if (value === null || typeof value === 'boolean') return value
  if (typeof value === 'string') {
    limits.bytes += value.length * 2
    if (limits.bytes > maxArgumentBytes) throw new Error('Invalid SDK arguments')
    return value
  }
  if (typeof value === 'number') return Number.isFinite(value) ? value : null
  if (typeof value === 'bigint') return value.toString()
  if (typeof value === 'undefined') return undefined
  if (value instanceof ArrayBuffer) {
    limits.bytes += value.byteLength
    if (limits.bytes > maxArgumentBytes) throw new Error('Invalid SDK arguments')
    return value.slice(0)
  }
  if (ArrayBuffer.isView(value)) {
    if (!(value.buffer instanceof ArrayBuffer)) throw new Error('Invalid SDK arguments')
    limits.bytes += value.byteLength
    if (limits.bytes > maxArgumentBytes) throw new Error('Invalid SDK arguments')
    return value
  }
  if (typeof value !== 'object') throw new Error('Invalid SDK arguments')
  if (ancestors.has(value)) throw new Error('Invalid SDK arguments')

  ancestors.add(value)
  try {
    if (Array.isArray(value)) {
      const result: any[] = []
      for (let index = 0; index < value.length; index += 1) {
        const descriptor = Object.getOwnPropertyDescriptor(value, String(index))
        if (descriptor && !('value' in descriptor)) throw new Error('Invalid SDK arguments')
        result.push(copySdkArgument(descriptor ? descriptor.value : undefined, limits, depth + 1, ancestors))
      }
      return result
    }

    const keys = Object.keys(value)
    const result: Record<string, any> = Object.create(null)
    for (const key of keys) {
      if (blockedPropertyNames.has(key)) throw new Error('Invalid SDK arguments')
      const descriptor = Object.getOwnPropertyDescriptor(value, key)
      if (!descriptor || !('value' in descriptor)) throw new Error('Invalid SDK arguments')
      result[key] = copySdkArgument(descriptor.value, limits, depth + 1, ancestors)
    }
    return result
  } finally {
    ancestors.delete(value)
  }
}

function getSdkRoot(path: string[]): any {
  let value: any = remote
  for (const segment of path) {
    value = value[segment]
    if (value === null || value === undefined) throw new Error('SDK is not ready')
  }
  return value
}

function newHandle(value: any, kind: HandleKind, receiver?: any, methodName?: string): number {
  if ((typeof value !== 'object' && typeof value !== 'function') || value === null) {
    throw new Error('Invalid SDK result')
  }
  const priorId = typeof value === 'object' ? objectHandleIds.get(value) : undefined
  if (priorId && remoteHandles.get(priorId)?.kind === kind) return priorId
  if (remoteHandles.size >= 2048) throw new Error('SDK bridge capacity exceeded')

  const id = nextHandleId++
  remoteHandles.set(id, { kind, value, receiver, methodName })
  if (typeof value === 'object') objectHandleIds.set(value, id)
  return id
}

function releaseHandle(handleId: unknown): void {
  if (typeof handleId === 'number' && Number.isSafeInteger(handleId)) remoteHandles.delete(handleId)
}

function serializeResult(value: any, handleKind: HandleKind = 'sdk'): BridgeResult {
  const handles: ResultHandle[] = []
  const ancestors = new WeakSet<object>()

  const copy = (item: any, itemPath: PathSegment[], depth: number, receiver?: any, methodName?: string): any => {
    if (item === null || typeof item === 'string' || typeof item === 'boolean') return item
    if (typeof item === 'number') return Number.isFinite(item) ? item : null
    if (typeof item === 'bigint') return item.toString()
    if (typeof item === 'undefined') return null
    if (typeof item === 'function') {
      handles.push({ path: itemPath, id: newHandle(item, handleKind, receiver, methodName) })
      return null
    }
    if (depth > 20 || typeof item !== 'object') return null
    if (item instanceof ArrayBuffer) return item
    if (ArrayBuffer.isView(item)) {
      return new Uint8Array(item.buffer, item.byteOffset, item.byteLength)
    }
    if (item instanceof Date) return item.toISOString()
    if (ancestors.has(item)) {
      handles.push({ path: itemPath, id: newHandle(item, handleKind) })
      return null
    }

    let prototype: object | null
    try {
      prototype = Object.getPrototypeOf(item)
    } catch (_) {
      handles.push({ path: itemPath, id: newHandle(item, handleKind) })
      return null
    }

    if (Array.isArray(item)) {
      ancestors.add(item)
      if (item.length > 4096) throw new Error('SDK result exceeds bridge limits')
      const result = item.map((entry, index) => copy(entry, [...itemPath, index], depth + 1, item, String(index)))
      ancestors.delete(item)
      return result
    }

    if (prototype !== Object.prototype && prototype !== null) {
      handles.push({ path: itemPath, id: newHandle(item, handleKind) })
      return null
    }

    const keys = Object.keys(item)
    if (keys.length > 2048) throw new Error('SDK result exceeds bridge limits')
    const result: Record<string, any> = Object.create(null)
    ancestors.add(item)
    for (const key of keys) {
      if (blockedPropertyNames.has(key)) continue
      result[key] = copy(item[key], [...itemPath, key], depth + 1, item, key)
    }
    ancestors.delete(item)
    return result
  }

  return { value: copy(value, [], 0), handles }
}

function replaceAtPath(root: any, path: PathSegment[], value: any): void {
  if (!Array.isArray(path) || path.length > 21) throw new Error('Invalid SDK arguments')
  if (path.length === 0) throw new Error('Invalid SDK arguments')
  let parent = root
  for (const segment of path.slice(0, -1)) {
    if (typeof segment === 'number') {
      if (!Array.isArray(parent) || !Number.isInteger(segment) || segment < 0 || segment >= parent.length) throw new Error('Invalid SDK arguments')
    } else if (!isSafePropertyName(segment)) {
      throw new Error('Invalid SDK arguments')
    }
    if (!Object.prototype.hasOwnProperty.call(parent, segment)) throw new Error('Invalid SDK arguments')
    parent = parent[segment]
    if (parent === null || typeof parent !== 'object') throw new Error('Invalid SDK arguments')
  }
  const finalSegment = path[path.length - 1]
  if (typeof finalSegment === 'number') {
    if (!Array.isArray(parent) || !Number.isInteger(finalSegment) || finalSegment < 0 || finalSegment >= parent.length) throw new Error('Invalid SDK arguments')
  } else if (!isSafePropertyName(finalSegment)) {
    throw new Error('Invalid SDK arguments')
  }
  if (!Object.prototype.hasOwnProperty.call(parent, finalSegment)) throw new Error('Invalid SDK arguments')
  parent[finalSegment] = value
}

function resolveSdkReference(reference: SpecialArg['reference']): any {
  if (!reference || typeof reference !== 'object' || Array.isArray(reference)) throw new Error('Invalid SDK reference')
  if (reference.kind === 'path') return getSdkRoot(validateSdkPath(reference.path, true))
  if (reference.kind === 'handle') {
    const id = reference.handleId
    if (!Number.isSafeInteger(id)) throw new Error('Invalid SDK reference')
    const entry = remoteHandles.get(id as number)
    if (!entry || entry.kind !== 'sdk') throw new Error('Invalid SDK reference')
    return entry.value
  }
  throw new Error('Invalid SDK reference')
}

function decodeArguments(args: unknown, specials: unknown, callbacks: unknown): any[] {
  if (!Array.isArray(args) || args.length > 64 || !Array.isArray(specials) || specials.length > 256 || !Array.isArray(callbacks) || callbacks.length > 256) {
    throw new Error('Invalid SDK arguments')
  }
  if (!(callbacks as unknown[]).every(callback => typeof callback === 'function')) throw new Error('Invalid SDK callback')
  const limits: ArgumentLimits = { nodes: 0, bytes: 0 }
  const safeArgs = copySdkArgument(args, limits) as any[]
  const safeSpecials = copySdkArgument(specials, limits) as SpecialArg[]
  const seenPaths = new Set<string>()
  for (const value of safeSpecials) {
    if (!value || (value.kind !== 'callback' && value.kind !== 'sdk-reference')) throw new Error('Invalid SDK arguments')
    const pathKey = JSON.stringify(value.path)
    if (seenPaths.has(pathKey)) throw new Error('Invalid SDK arguments')
    seenPaths.add(pathKey)
    if (value.kind === 'callback') {
      const index = value.callbackIndex
      if (!Number.isInteger(index) || (index as number) < 0 || (index as number) >= callbacks.length || typeof callbacks[index as number] !== 'function') {
        throw new Error('Invalid SDK callback')
      }
      const callback = callbacks[index as number] as (...args: any[]) => any
      replaceAtPath(safeArgs, value.path, (...callbackArgs: any[]) => callback(...callbackArgs.map(arg => serializeResult(arg))))
    } else {
      replaceAtPath(safeArgs, value.path, resolveSdkReference(value.reference))
    }
  }
  return safeArgs
}

function invokeFunction(method: any, receiver: any, methodName: string | undefined, argsInput: unknown, specials: unknown, callbacks: unknown, kind: HandleKind): BridgeResult | Promise<BridgeResult> {
  if (typeof method !== 'function') throw new Error('Invalid SDK operation')
  const args = decodeArguments(argsInput, specials, callbacks)
  if (kind === 'sdk' && methodName === 'SetPipeName') validatePipeNameArguments(args)
  const result = method.apply(receiver, args)
  return result && typeof result.then === 'function'
    ? result.then((value: any) => serializeResult(value, kind))
    : serializeResult(result, kind)
}

function invokeMethod(receiver: any, methodName: string, argsInput: unknown, specials: unknown, callbacks: unknown, kind: HandleKind): BridgeResult | Promise<BridgeResult> {
  if (typeof receiver === 'function') throw new Error('Invalid SDK operation')
  return invokeFunction(receiver[methodName], receiver, methodName, argsInput, specials, callbacks, kind)
}

function invokeSdkMethod(pathInput: unknown, argsInput: unknown, specials: unknown, callbacks: unknown): BridgeResult | Promise<BridgeResult> {
  try {
    const path = validateSdkPath(pathInput)
    const receiver = getSdkRoot(path.slice(0, -1))
    return invokeMethod(receiver, path[path.length - 1], argsInput, specials, callbacks, 'sdk')
  } catch (_) {
    throw new Error('SDK operation failed')
  }
}

function invokeHandleMethod(handleId: unknown, pathInput: unknown, argsInput: unknown, specials: unknown, callbacks: unknown): BridgeResult | Promise<BridgeResult> {
  try {
    if (!Number.isSafeInteger(handleId)) throw new Error('Invalid SDK handle')
    const entry = remoteHandles.get(handleId as number)
    if (!entry) throw new Error('Invalid SDK handle')
    const directCall = Array.isArray(pathInput) && pathInput.length === 0 &&
      entry.kind === 'sdk' && typeof entry.value === 'function'
    if (directCall) return invokeFunction(entry.value, entry.receiver, entry.methodName, argsInput, specials, callbacks, entry.kind)

    const path = validateHandlePath(pathInput)
    if (entry.kind === 'native' && (!isRawDataDocument() || path.length !== 1 || !nativeMethods.has(path[0]))) {
      throw new Error('Invalid native operation')
    }

    let receiver = entry.value
    for (const segment of path.slice(0, -1)) {
      receiver = receiver[segment]
      if (receiver === null || receiver === undefined) throw new Error('Invalid SDK operation')
    }
    return invokeMethod(receiver, path[path.length - 1], argsInput, specials, callbacks, entry.kind)
  } catch (_) {
    throw new Error('SDK operation failed')
  }
}

function getAppInfo(): { platform: string; pipeParams: any } {
  try {
    return {
      platform: String(remote.app.platform || process.platform),
      pipeParams: serializeResult(remote.app.pipeParams || null).value
    }
  } catch (_) {
    return { platform: process.platform, pipeParams: null }
  }
}

async function getDesktopSources(options: unknown): Promise<any[]> {
  try {
    return await ipcRenderer.invoke('get-desktop-sources', options)
  } catch (_) {
    throw new Error('Unable to list capture sources')
  }
}

function openRawDataWindow(): void {
  ipcRenderer.invoke('open-rawdata-window').catch(() => console.error('Unable to open RawData window'))
}

function sendRawDataMeetingStatus(meetingStatus: number, result: number): void {
  if (Number.isSafeInteger(meetingStatus) && Number.isSafeInteger(result)) {
    ipcRenderer.send('rawdata-meeting-status', meetingStatus, result)
  }
}

function onRawDataMeetingStatus(callback: (meetingStatus: number, result: number) => void): () => void {
  if (typeof callback !== 'function') throw new Error('Invalid RawData status callback')
  const listener = (_event: Electron.IpcRendererEvent, meetingStatus: unknown, result: unknown) => {
    if (Number.isSafeInteger(meetingStatus) && Number.isSafeInteger(result)) {
      callback(meetingStatus as number, result as number)
    }
  }
  ipcRenderer.on('rawdata-meeting-status', listener)
  return () => ipcRenderer.removeListener('rawdata-meeting-status', listener)
}

function getRawDataAddon(rawDataAddon?: any): BridgeResult {
  if (!rawDataAddon) throw new Error('Raw data is available only in its dedicated window')
  const handleId = newHandle(rawDataAddon, 'native')
  return { value: null, handles: [{ path: [], id: handleId }] }
}

export function installPreloadBridge(loadRawDataAddon?: () => any, serializePipeParams?: (params: any) => Uint8Array): void {
  const resolveRawDataAddon = () => isRawDataDocument() ? loadRawDataAddon?.() : undefined
  contextBridge.exposeInMainWorld('zoomElectronBridge', {
    getAppInfo,
    notifyAuthSuccess: () => ipcRenderer.invoke('auth-success'),
    isSdkReady: () => Boolean(remote.app.zoomSdkModule),
    invokeSdkMethod,
    invokeHandleMethod,
    getDesktopSources,
    showRecordingDirectoryDialog: () => ipcRenderer.invoke('show-recording-directory-dialog'),
    openExternal: (url: unknown) => ipcRenderer.invoke('open-external', url),
    openRawDataWindow,
    sendRawDataMeetingStatus,
    onRawDataMeetingStatus,
    closeCurrentWindow: () => ipcRenderer.send('close-current-window'),
    releaseHandle,
    setRawDataPipeInitParam: () => setRawDataPipeInitParam(resolveRawDataAddon(), serializePipeParams),
    getRawDataAddon: () => getRawDataAddon(resolveRawDataAddon())
  })
}

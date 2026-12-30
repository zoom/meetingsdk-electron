import { installPreloadBridge } from './preloadBridge'

let rawDataAddon: any
let rawDataAddonLoaded = false

installPreloadBridge(() => {
  if (!rawDataAddonLoaded) {
    rawDataAddonLoaded = true
    try {
      require('@nativeSdk/zoomsdk_napi_util.node')
      rawDataAddon = require('@nativeSdk/zoomsdk_render.node').exports()
    } catch (error) {
      console.error('Failed to load raw data addon:', error)
    }
  }
  return rawDataAddon
}, params => {
  const { SetPipeInitParams } = require('../lib/electron_sdk_pb.js')
  const message = new SetPipeInitParams()
  message.setVideopipename(params.videoPipeName)
  message.setSharepipename(params.sharePipeName)
  message.setAudiopipename(params.audioPipeName)
  message.setMaxreadlength(params.maxReadLength)
  return message.serializeBinary()
})

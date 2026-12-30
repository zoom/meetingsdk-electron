import type { Ref } from 'vue'
import { ZoomSDKRawDataType, SDKRawDataError } from '../../../../lib/settings.js'

export default function (libuvAddon: any, zoomRawData: any, subscribedVideoList: Ref<any[]>) {
  const remote = window.require('@electron/remote')
  const zoomMeetingParticipants = remote.app.zoomSdkModule.Meeting.GetMeetingParticipantsCtrl()
  const videoLibuvClientObj = libuvAddon.GetVideoLibuvClientObj()
  
  const startVideoClient = () => {
    videoLibuvClientObj.StartVideoClient()
  }

  const stopVideoClient = () => {
    videoLibuvClientObj.StopVideoClient()
  }

  const startPreviewDevice = () => {
    let obj = {
      subscribeId: 0,
      rawdataType: ZoomSDKRawDataType.RAW_DATA_TYPE_VIDEO,
      recv_handle: 3
    }
    zoomRawData.Subscribe(obj)
  }
  
  const handleSubscribeVideo = (resolution: number, recv_handle: number, subscribeId: number) => {
    let obj = {resolution, recv_handle}
    zoomRawData.SetRawDataResolution(obj)
    let subscribeObj = {
      subscribeId,
      rawdataType: ZoomSDKRawDataType.RAW_DATA_TYPE_VIDEO,
      recv_handle: recv_handle
    }
    const ret = zoomRawData.Subscribe(subscribeObj)
    if (ret == SDKRawDataError.SDKRawDataError_SUCCESS || ret == SDKRawDataError.SDKRawDataError_NO_VIDEO_DATA) {
      subscribedVideoList.value[recv_handle] = zoomMeetingParticipants.GetUserInfoByUserID(subscribeId)
    }
  }

  const handleUnSubscribeVideo = (recv_handle: number) => {
    let obj = {recv_handle}
    let ret = zoomRawData.UnSubscribe(obj);
    if (ret == SDKRawDataError.SDKRawDataError_SUCCESS) {
      subscribedVideoList.value[recv_handle] = null
    }
  }

  return {
    videoLibuvClientObj,
    startVideoClient,
    startPreviewDevice, 
    handleSubscribeVideo,
    handleUnSubscribeVideo,
    stopVideoClient
  }
}

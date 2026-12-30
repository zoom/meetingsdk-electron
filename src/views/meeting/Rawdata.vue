<template>
  <div class="meeting">
    <div class="controller">
      <el-divider>Video</el-divider>
      <div class="in-line">
        <span>User List</span>
        <el-select v-model="active_user" placeholder="Select" @focus="rawDataClients?.user.getParticipantsList()">
          <el-option v-for="(item, index) in userList" :key="item.value" :label="item.label" :value="item.value"></el-option>
        </el-select>
      </div>
      <div class="in-line">
        <span>Resolution</span>
        <el-select v-model="video_resolution" placeholder="Select">
          <el-option v-for="(item, index) in resolution_options" :key="index" :label="item.label" :value="item.value"></el-option>
        </el-select>
      </div>
      <div class="in-line">
        <span>Recever Handle</span>
        <el-select v-model="subVideo_recever_handle" placeholder="Select">
          <el-option v-for="(item, index) in 4" :key="index" :label="`recv_handle_${index}`" :value="index"></el-option>
        </el-select>
      </div>
      <el-button type="primary" round plain :disabled="!initialized || userList.length == 0" @click="rawDataClients?.video.handleSubscribeVideo(video_resolution, subVideo_recever_handle, active_user)">Subscribe Video</el-button>
      <div class="in-line">
        <span>Recever Handle</span>
        <el-select v-model="unSubVideo_recever_handle" placeholder="Select">
          <el-option v-for="(item, index) in 4" :key="index" :label="`recv_handle_${index}`" :value="index"></el-option>
        </el-select>
      </div>
      <el-button type="primary" round plain :disabled="!initialized || userList.length == 0" @click="rawDataClients?.video.handleUnSubscribeVideo(unSubVideo_recever_handle)">UnSubscribe Video</el-button>
      <el-divider>Share</el-divider>
      <div class="in-line">
        <span>Sharing List</span>
        <el-select v-model="active_share" placeholder="Select">
          <el-option v-for="(item, index) in shareUserList" :key="index" :label="item.label" :value="item.value"></el-option>
        </el-select>
      </div>
      <div class="in-line">
        <span>Resolution</span>
        <el-select v-model="share_resolution" placeholder="Select" @change="rawDataClients?.share.changeShareRawDataResolution(share_resolution)">
          <el-option v-for="(item, index) in resolution_options" :key="index" :label="item.label" :value="item.value"></el-option>
        </el-select>
      </div>
      <el-button type="primary" round plain :disabled="!initialized || shareUserList.length == 0" @click="rawDataClients?.share.handleSubscribeShare(share_resolution, active_share)">Subscribe Share</el-button>
      <el-button type="primary" round plain :disabled="!initialized || shareUserList.length == 0" @click="rawDataClients?.share.handleUnSubscribeShare">UnSubscribe Share</el-button>
      <el-divider>Audio</el-divider>
      <el-button type="primary" round plain :disabled="!initialized" @click="rawDataClients?.audio.handleSubscribeAudio">Subscribe Audio</el-button>
      <el-button type="primary" round plain :disabled="!initialized" @click="rawDataClients?.audio.handleUnsubscribeAudio">UnSubscribe Audio</el-button>
    </div>
    <div class="render">
      <el-divider>Share</el-divider>
      <canvas width="605" height="341" id="canvasShare"></canvas>
      <el-divider>Video</el-divider>
      <div class="video-render">
        <div class="item" v-for="(item, index) in 4" :key="index">
          <canvas width="300" height="168.75" :id="`canvasVideo${index}`"></canvas>
          <div class="tag" v-if="subscribedVideoList[index]">{{subscribedVideoList[index].userName}}</div>
        </div>
      </div>
    </div>
  </div>
</template>

<script setup lang="ts">
import { ref, shallowRef, onMounted, onBeforeUnmount } from 'vue'
import { ZoomMeetingStatus, ShareStatus, RawDataStatus } from '../../../lib/settings.js'
import CanvasRender from '../../assets/ts/CanvasRender.js'
import rawDataUser from '../../assets/ts/rawdata/user'
import rawDataAudio from '../../assets/ts/rawdata/audio'
import rawDataVideo from '../../assets/ts/rawdata/video'
import rawDataShare from '../../assets/ts/rawdata/share'
const active_user = ref()
const userList = ref<any[]>([])
const subscribedVideoList = ref<any[]>([])
let remote: any, zoomMeeting: any, zoomRawData: any, zoomMeetingVideo: any, zoomMeetingShare: any, zoomMeetingParticipants: any
type RawDataClients = {
  user: ReturnType<typeof rawDataUser>
  video: ReturnType<typeof rawDataVideo>
  share: ReturnType<typeof rawDataShare>
  audio: ReturnType<typeof rawDataAudio>
}
const rawDataClients = shallowRef<RawDataClients>()
const resolution_options = ref([{label: '90P', value: 0}, {label: '180P', value: 1}, {label: '360P', value: 2}, {label: '720P', value: 3}])
const video_resolution = ref(0)
const subVideo_recever_handle = ref(0)
const unSubVideo_recever_handle = ref(0)
const active_share = ref()
const shareUserList = ref<any[]>([])
const share_resolution = ref(3)
let rawdataStatusObj: any = {}
let unsubscribeMeetingStatus: (() => void) | undefined
let disposed = false
const initialized = ref(false)
let renderFrame = 0
let initializeFrame = 0
let pendingMeetingStatus: [number, number] | undefined
let videoRenderList: any = [null, null, null, null], shareRender: any
let croppingParams = {
  top: '0',
  left: '0',
  width: '1280',
  height: '720',
  rotation: '0'
}

const meetingstatuscb = (meetingStatus: number, result: number) => {
  let statusContent = Object.keys(ZoomMeetingStatus).find(k => ZoomMeetingStatus[k] == meetingStatus)
  console.log('meetingstatuscb', meetingStatus, result, statusContent)
  if (statusContent == 'MEETING_STATUS_INMEETING') {
    rawDataClients.value?.user.getParticipantsList()
    rawDataClients.value?.video.handleUnSubscribeVideo(3)
  } else if (statusContent == 'MEETING_STATUS_DISCONNECTING') {
    rawDataClients.value?.video.stopVideoClient()
    rawDataClients.value?.share.stopShareClient()
    rawDataClients.value?.audio.stopAudioClient()
    remote.getCurrentWindow().close()
  }
}

const onRawDataStatusChanged = (status: number, recv_handle: number) => {
  console.log('onRawDataStatusChanged', status, recv_handle)
  rawdataStatusObj[recv_handle] = status
  if (status == RawDataStatus.RawData_Off) {
    if (recv_handle === rawDataClients.value?.share.shareRecvHandle) {
      shareRender.clear()
    } else {
      videoRenderList[recv_handle].clear()
    }
  }
}

const onUserJoin = (userId_list: any) => {
  console.log('onUserJoin', userId_list)
  for (let i = 0; i < userId_list.length; i++) {
    let userObj = zoomMeetingParticipants.GetUserInfoByUserID(userId_list[i].userid)
    console.log('onUserJoin', userObj)
    if (userObj?.userID) {
      let obj = {
        value: userObj.userID,
        label: `${userObj.userName} - ${userObj.isVideoOn ? 'video on': 'video off'}`
      }
      userList.value.unshift(obj)
    }
  }
}

const onUserLeft = (userId_list: any) => {
  console.log('onUserLeft', userId_list);
  let tempList = [...userList.value]
  for (let index = 0; index < userId_list.length; index++) {
    for (let t_index = 0; t_index < tempList.length; t_index++) {
      if (tempList[t_index].value == userId_list[index].userid) {
        tempList[t_index] = null
        break
      }
    }
    userList.value = tempList.filter((item: object) => item)
    if (userId_list[index].userid == active_user.value) {
      active_user.value = userList.value[0]?.value
    }
    for (let sub_index = 0; sub_index < subscribedVideoList.value.length; sub_index++) {
      if (subscribedVideoList.value[sub_index]&&subscribedVideoList.value[sub_index].userID == userId_list[index].userid) {
        rawDataClients.value?.video.handleUnSubscribeVideo(sub_index)
        videoRenderList[sub_index].clear()
      }
    }
  }
}

const onUserVideoStatusChange = (videoStatus: any) => {
  console.log('onUserVideoStatusChange', videoStatus)
  for (let k = 0; k < userList.value.length; k++) {
    if (userList.value[k].value == videoStatus.userId) {
      let userName = userList.value[k].label.split(' - ')[0]
      let newVideoStatus = videoStatus.videoStatus == 0 ? 'video on' : 'video off'
      userList.value[k].label = `${userName} - ${newVideoStatus}`
    }
  }
}

const onRenderVideoRawDataReceived = (format: string, recv_handle: number, databuf: any) => {
  let formatList = format.split(';');
  croppingParams.width = formatList[2];
  croppingParams.height = formatList[3];
  croppingParams.rotation = formatList[4];
  let data = new Uint8Array(databuf);
  if (rawdataStatusObj[recv_handle] == RawDataStatus.RawData_On) {
    videoRenderList[recv_handle].drawNextOuptutPictureGL(croppingParams.width, croppingParams.height, croppingParams, data, croppingParams.rotation, 1);
  }
}

const onSharingStatus = (shareInfo: any) => {
  console.log('onSharingStatus', shareInfo);
  if (shareInfo.status == ShareStatus.Sharing_Other_Share_Begin) {
    let userObj = zoomMeetingParticipants.GetUserInfoByUserID(shareInfo.userid);
    let obj = {
      value: shareInfo.shareSourceID,
      label: `${userObj.userName} - ${shareInfo.shareSourceID}`
    }
    shareUserList.value.unshift(obj)
    if (!active_share.value) {
      active_share.value = obj.value
    }
  } else if (shareInfo.status == ShareStatus.Sharing_Other_Share_End) {
    let tempList = [...shareUserList.value]
    for (let i = 0; i < tempList.length; i++) {
      if (shareInfo.shareSourceID == tempList[i].value) {
        tempList[i] = null
        break;
      }
    }
    shareUserList.value = tempList.filter((item: object) => item)
    if (shareInfo.shareSourceID == active_share.value) {
      rawDataClients.value?.share.handleUnSubscribeShare()
      active_share.value = shareUserList.value[0]?.value ?? ''
      shareRender.clear()
    }
  }
}

const onRenderShareRawDataReceived = (format: string, recv_handle: number, databuf: any) => {
  let formatList = format.split(';');
  croppingParams.width = formatList[2];
  croppingParams.height = formatList[3];
  croppingParams.rotation = formatList[4];
  let data = new Uint8Array(databuf);
  if (rawdataStatusObj[recv_handle] == RawDataStatus.RawData_On) {
    shareRender.drawNextOuptutPictureGL(croppingParams.width, croppingParams.height, croppingParams, data, croppingParams.rotation, 1);
  }
}

const beforeUnload = () => {
  disposed = true
  cancelAnimationFrame(renderFrame)
  cancelAnimationFrame(initializeFrame)
  if (zoomRawData) {
    for (let i = 0; i <= 4; i++) {
      let obj = {
        recv_handle: i
      }
      zoomRawData.UnSubscribe(obj)
      zoomRawData.DestroyRenderer(obj)
    }
  }
  zoomMeeting?.LeaveMeeting()
}

const initializeRawData = () => {
  if (disposed || initialized.value) return
  try {
    remote = window.require('@electron/remote')
    zoomMeeting = remote.app.zoomSdkModule.Meeting
    zoomRawData = remote.app.zoomSdk.RawData()
    zoomMeetingVideo = remote.app.zoomSdkModule.Meeting.GetMeetingVideo()
    zoomMeetingShare = remote.app.zoomSdkModule.Meeting.GetMeetingShare()
    zoomMeetingParticipants = remote.app.zoomSdkModule.Meeting.GetMeetingParticipantsCtrl()

    const libuvAddon = window.require('zoom-meeting-sdk/rawdata').exports()
    console.log('SetPipeClientInitParam', window.zoomElectronBridge.setRawDataPipeInitParam())
    const userClient = rawDataUser(active_user, userList)
    userClient.setMeetingHostChangeCB()

    const videoClient = rawDataVideo(libuvAddon, zoomRawData, subscribedVideoList)

    const shareClient = rawDataShare(libuvAddon, zoomRawData)

    const audioClient = rawDataAudio(libuvAddon, zoomRawData)
    rawDataClients.value = { user: userClient, video: videoClient, share: shareClient, audio: audioClient }

    for (let i = 0; i <= 4; i++) {
      zoomRawData.CreateRenderer({ recv_handle: i })
    }
    for (let i = 0; i < 4; i++) {
      videoRenderList[i] = new CanvasRender(document.querySelector(`#canvasVideo${i}`))
      videoRenderList[i].clear()
    }
    shareRender = new CanvasRender(document.querySelector('#canvasShare'))
    shareRender.clear()

    zoomMeetingParticipants.SetMeetingUserJoinCB(onUserJoin)
    zoomMeetingParticipants.SetMeetingUserLeftCB(onUserLeft)
    let ret = zoomMeetingVideo.MeetingVideo_SetMeetingVideoStatusCB(onUserVideoStatusChange)
    console.log('MeetingVideo_SetMeetingVideoStatusCB', ret)
    ret = zoomRawData.SetonRawDataStatusChangedCB(onRawDataStatusChanged)
    console.log('SetonRawDataStatusChangedCB', ret)
    ret = videoClient.videoLibuvClientObj.SetRenderVideoRawDataCB(onRenderVideoRawDataReceived)
    console.log('SetRenderVideoRawDataCB', ret)
    ret = zoomMeetingShare.MeetingShare_SetOnSharingStatusCB(onSharingStatus)
    console.log('MeetingShare_SetOnSharingStatusCB', ret)
    ret = shareClient.shareLibuvClientObj.SetRenderShareRawDataCB(onRenderShareRawDataReceived)
    console.log('SetRenderShareRawDataCB', ret)

    videoClient.startVideoClient()
    shareClient.startShareClient()
    audioClient.initializeAudioClient()
    videoClient.startPreviewDevice()
    initialized.value = true
    if (pendingMeetingStatus) meetingstatuscb(...pendingMeetingStatus)
    pendingMeetingStatus = undefined
  } catch (error) {
    console.error('Failed to initialize RawData:', error)
  }
}

onMounted(() => {
  unsubscribeMeetingStatus = window.zoomElectronBridge.onRawDataMeetingStatus((meetingStatus, result) => {
    if (initialized.value) meetingstatuscb(meetingStatus, result)
    else pendingMeetingStatus = [meetingStatus, result]
  })
  window.addEventListener('beforeunload', beforeUnload)
  renderFrame = requestAnimationFrame(() => {
    initializeFrame = requestAnimationFrame(initializeRawData)
  })
})

onBeforeUnmount(() => {
  disposed = true
  cancelAnimationFrame(renderFrame)
  cancelAnimationFrame(initializeFrame)
  unsubscribeMeetingStatus?.()
  window.removeEventListener('beforeunload', beforeUnload)
})
</script>
<style scoped lang="scss">
.meeting {
  display: flex;
  justify-content:center;
  padding: 10px 20px 20px;
  .controller {
    width: 310px;
    margin-right: 30px;
    .in-line {
      flex-wrap: nowrap;
      span {
        width: 130px;
      }
    }
  }
  .render {
    .video-render {
      width: 630px;
      text-align: justify;
      .item {
        display: inline-block;
        width: 300px;
        margin: 5px 3px 0 0;
        position: relative;
        .tag {
          position: absolute;
          bottom: 5px;
          left: 0;
          padding: 2px 6px;
          font-size: 12px;
          color: #fff;
          font-weight: 100;
          background: rgba(0, 0, 0, 0.4);
        }
      }
    }
  }
}
</style>

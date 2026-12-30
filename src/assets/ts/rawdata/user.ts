import type { Ref } from 'vue'

export default function (active_user: Ref<any>, userList: Ref<any[]>) {
  const remote = window.require('@electron/remote')
  const zoomMeetingParticipants = remote.app.zoomSdkModule.Meeting.GetMeetingParticipantsCtrl()
  
  const getParticipantsList = async() => {
    userList.value = []
    let tempList = await zoomMeetingParticipants.GetParticipantsList();
    for (let i = 0; i < tempList.length; i++) {
      let userObj = await zoomMeetingParticipants.GetUserInfoByUserID(tempList[i].userid)
      let obj = {
        value: userObj.userID,
        label: `${userObj.userName} - ${userObj.isVideoOn ? 'video on': 'video off'}`
      }
      userList.value.push(obj)
    }
    if (!active_user.value && userList.value.length > 0) {
      active_user.value = userList.value[0].value
    }
  }
  
  const onHostChangeNotification = (userid: number) => {
    console.log('onHostChangeNotification', userid);
  }
  
  const setMeetingHostChangeCB = () => zoomMeetingParticipants.SetMeetingHostChangeCB(onHostChangeNotification)

  return {
    getParticipantsList,
    setMeetingHostChangeCB
  }
}

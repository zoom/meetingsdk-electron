#pragma once
#include "common_include.h"
BEGIN_ZOOM_SDK_NAMESPACE
class IMeetingServiceWrap;
IMeetingShareController* InitIMeetingShareControllerFunc(IMeetingShareCtrlEvent* pEvent, IMeetingServiceWrap* pOwner);
void UninitIMeetingShareControllerFunc(IMeetingShareController* obj);
BEGIN_CLASS_DEFINE_WITHCALLBACK(IMeetingShareController, IMeetingShareCtrlEvent)
NORMAL_CLASS(IMeetingShareController)
INIT_UNINIT_WITHEVENT_AND_OWNSERVICE(IMeetingShareController, IMeetingServiceWrap)
virtual SDKError SetEvent(IMeetingShareCtrlEvent* pEvent)
{
	external_cb = pEvent;
	return SDKERR_SUCCESS;
}
//virtual SDKError StartAppShare(HWND hwndSharedApp) = 0;
DEFINE_FUNC_1(StartAppShare, SDKError, HWND, hwndSharedApp)
//virtual SDKError StartMonitorShare(const zchar_t* monitorID) = 0;
DEFINE_FUNC_1(StartMonitorShare, SDKError, const zchar_t*, monitorID)
//virtual SDKError StartAirPlayShare() = 0;
DEFINE_FUNC_0(StartAirPlayShare, SDKError)
//virtual SDKError StartWhiteBoardShare() = 0;
DEFINE_FUNC_0(StartWhiteBoardShare, SDKError)
//virtual SDKError IsSupportAdvanceShareOption(AdvanceShareOption option_) = 0;
DEFINE_FUNC_1(IsSupportAdvanceShareOption, SDKError, AdvanceShareOption, option_)
//virtual SDKError StartShareFrame() = 0;
DEFINE_FUNC_0(StartShareFrame, SDKError)
//virtual SDKError StartSharePureComputerAudio() = 0;
DEFINE_FUNC_0(StartSharePureComputerAudio, SDKError)
//virtual SDKError StartShareCamera() = 0;
DEFINE_FUNC_0(StartShareCamera, SDKError)
//virtual SDKError ShowSharingAppSelectWnd() = 0;
DEFINE_FUNC_0(ShowSharingAppSelectWnd, SDKError)

//virtual SDKError StopShare() = 0;
DEFINE_FUNC_0(StopShare, SDKError)
//virtual SDKError BlockWindowFromScreenshare(bool bBlock, HWND hWnd) = 0;
DEFINE_FUNC_3(BlockWindowFromScreenshare, SDKError, bool, bBlock, HWND, hWnd, bool, bChangeWindowStyle)
#if defined(WIN32)
//virtual SDKError SwitchToFitWindowModeWhenViewShare(SDKViewType type) = 0;
DEFINE_FUNC_1(SwitchToFitWindowModeWhenViewShare, SDKError, SDKViewType, type)
#endif
//virtual SDKError PauseCurrentSharing() = 0;
DEFINE_FUNC_0(PauseCurrentSharing, SDKError)
//virtual SDKError ResumeCurrentSharing() = 0;
DEFINE_FUNC_0(ResumeCurrentSharing, SDKError)
//virtual IList<unsigned int >* GetViewableSharingUserList() = 0;
DEFINE_FUNC_0(GetViewableSharingUserList, IList<unsigned int >*)
////virtual IList<ZoomSDKSharingSourceInfo>* GetSharingSourceInfoList(unsigned int userID) = 0;
DEFINE_FUNC_1(GetSharingSourceInfoList, IList<ZoomSDKSharingSourceInfo>*, unsigned int, userID)
//virtual SDKError ShowShareOptionDialog() = 0;
DEFINE_FUNC_0(ShowShareOptionDialog, SDKError)
//virtual SDKError IsShareLocked(bool& bLocked) = 0;
DEFINE_FUNC_1(IsShareLocked, SDKError, bool&, bLocked)

//virtual SDKError EnableShareComputerSound(bool bEnable) = 0;
DEFINE_FUNC_1(EnableShareComputerSound, SDKError, bool, bEnable)
//virtual SDKError EnableOptimizeForFullScreenVideoClip(bool bEnable) = 0;
DEFINE_FUNC_1(EnableOptimizeForFullScreenVideoClip, SDKError, bool, bEnable)
//virtual SDKError SetMultiShareSettingOptions(MultiShareOption shareOption) = 0;
DEFINE_FUNC_1(SetMultiShareSettingOptions, SDKError, MultiShareOption, shareOption)
//virtual SDKError GetMultiShareSettingOptions(MultiShareOption& shareOption) = 0;
DEFINE_FUNC_1(GetMultiShareSettingOptions, SDKError, MultiShareOption&, shareOption)
//virtual SDKError DisableViewerAnnotate(bool bDisable) = 0;
DEFINE_FUNC_1(DisableViewerAnnotate, SDKError, bool, bDisable)
//virtual bool IsWhiteboardLegalNoticeAvailable() = 0;
DEFINE_FUNC_0(IsWhiteboardLegalNoticeAvailable, bool)
//virtual const zchar_t* getWhiteboardLegalNoticesPrompt() = 0;
DEFINE_FUNC_0(getWhiteboardLegalNoticesPrompt, const zchar_t*)
//virtual const zchar_t* getWhiteboardLegalNoticesExplained() = 0;
DEFINE_FUNC_0(getWhiteboardLegalNoticesExplained, const zchar_t*)
//virtual SDKError SetAudioShareMode(AudioShareMode mode) = 0;
DEFINE_FUNC_1(SetAudioShareMode, SDKError, AudioShareMode, mode)
//virtual SDKError GetAudioShareMode(AudioShareMode& mode) = 0;
DEFINE_FUNC_1(GetAudioShareMode, SDKError, AudioShareMode&, mode)
//virtual bool CanSetVideoSharingQuality(ZoomSDKVideoSharingQuality quality, ShareType shareType) = 0;
DEFINE_FUNC_2(CanSetVideoSharingQuality, bool, ZoomSDKVideoSharingQuality, quality, ShareType, shareType)
//virtual SDKError SetVideoSharingQuality(ZoomSDKVideoSharingQuality quality) = 0;
DEFINE_FUNC_1(SetVideoSharingQuality, SDKError, ZoomSDKVideoSharingQuality, quality)
//virtual ZoomSDKVideoSharingQuality GetVideoSharingQuality() = 0;
DEFINE_FUNC_0(GetVideoSharingQuality, ZoomSDKVideoSharingQuality)

//virtual void onSharingStatus(ZoomSDKSharingSourceInfo shareInfo) = 0;
CallBack_FUNC_1(onSharingStatus, ZoomSDKSharingSourceInfo, shareInfo)
//virtual void onShareContentNotification(ZoomSDKSharingSourceInfo shareInfo) = 0;
CallBack_FUNC_1(onShareContentNotification, ZoomSDKSharingSourceInfo, shareInfo)
//virtual void onMultiShareSwitchToSingleShareNeedConfirm(IShareSwitchMultiToSingleConfirmHandler* handler_) = 0;	
CallBack_FUNC_1(onMultiShareSwitchToSingleShareNeedConfirm, IShareSwitchMultiToSingleConfirmHandler*, handler_)
//virtual void onShareSettingTypeChangedNotification(ShareSettingType type) = 0;
CallBack_FUNC_1(onShareSettingTypeChangedNotification, ShareSettingType, type)
//virtual void onSharedVideoEnded() = 0;
CallBack_FUNC_0(onSharedVideoEnded)
//virtual void onVideoFileSharePlayError(ZoomSDKVideoFileSharePlayError error) = 0;
CallBack_FUNC_1(onVideoFileSharePlayError, ZoomSDKVideoFileSharePlayError, error)
//virtual void onFailedToStartShare() = 0;
CallBack_FUNC_0(onFailedToStartShare)
//virtual void onOptimizingShareForVideoClipStatusChanged(ZoomSDKSharingSourceInfo shareInfo) = 0;
CallBack_FUNC_1(onOptimizingShareForVideoClipStatusChanged, ZoomSDKSharingSourceInfo, shareInfo)
//virtual void onAudioSharingStatusChanged(ZoomSDKSharingSourceInfo shareInfo) {}
CallBack_FUNC_1(onAudioSharingStatusChanged, ZoomSDKSharingSourceInfo, shareInfo)
//virtual void onFailedToShareAudio(ZoomSDKSharingSourceInfo shareInfo) {}
CallBack_FUNC_1(onFailedToShareAudio, ZoomSDKSharingSourceInfo, shareInfo)

//virtual void onVideoSharingQualityChanged(ZoomSDKVideoSharingQuality quality) = 0;
CallBack_FUNC_1(onVideoSharingQualityChanged, ZoomSDKVideoSharingQuality, quality)
END_CLASS_DEFINE(IMeetingShareController)
END_ZOOM_SDK_NAMESPACE

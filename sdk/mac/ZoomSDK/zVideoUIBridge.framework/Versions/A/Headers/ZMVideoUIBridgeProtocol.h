//
//  ZMVideoUIBridgeProtocol.h
//  VideoUIBridge
//
//  Created by Francis Zhuo on 2026/2/4.
//

#ifndef ZMVideoUIBridgeProtocol_h
#define ZMVideoUIBridgeProtocol_h

#ifdef __OBJC__

// MARK: - Shared
#import <zVideoUIBridge/IZMAuxUIMgr.h>
#import <zVideoUIBridge/IZMMTTabBarMgr.h>
#import <zVideoUIBridge/IZMMTStatusBarMgr.h>
#import <zVideoUIBridge/IZMMTDirectShareStateMirror.h>
#import <zVideoUIBridge/IZMMTMeetingInfoMgr.h>
#import <zVideoUIBridge/IZMBRTransformMgr.h>
#import <zVideoUIBridge/ZMMTShareViewStatusProtocol.h>
#import <zVideoUIBridge/ZMToolSuiteVideoUIEventProtocol.h>
#import <zVideoUIBridge/IZMMTSideBySideSplitDivider.h>
#import <zVideoUIBridge/IZMMTTabBarViewController.h>
#import <zVideoUIBridge/IZMMTTransitionViewController.h>
#import <zVideoUIBridge/IZMMTVideoTitlebarController.h>
#import <zVideoUIBridge/IZMBackStageViewMgr.h>
#import <zVideoUIBridge/IZMMTCompanionMgr.h>
#import <zVideoUIBridge/IZMMTActiveVideoMgr.h>
#import <zVideoUIBridge/IZMBandWidthLimitMgr.h>
#import <zVideoUIBridge/IZMClosedCaptionMgr.h>
#import <zVideoUIBridge/IZMConfReactionsMgr.h>
#import <zVideoUIBridge/IZMConfTipMgr.h>
#import <zVideoUIBridge/IZMMTTimerBtnController.h>
#import <zVideoUIBridge/IZMMTBillingBtnController.h>
#import <zVideoUIBridge/IZMLiveStreamIndicatorView.h>
#import <zVideoUIBridge/IZMMTTimerMenuMgr.h>
#import <zVideoUIBridge/IZMMTStudioRecordingMgr.h>
//#import <zVideoUIBridge/IZMFitBar.h>
//#import <zVideoUIBridge/IZMFitMgr.h>
#import <zVideoUIBridge/IZMAppSignalMgr.h>
#import <zVideoUIBridge/IZMFilePickerAppMgr.h>
#import <zVideoUIBridge/IZMGRMgr.h>
#import <zVideoUIBridge/IZMRemainTimeView.h>
#import <zVideoUIBridge/IZMMTBreakoutSessionMgr.h>
#import <zVideoUIBridge/IZMDialInPadMgr.h>
#import <zVideoUIBridge/ZMInviteDialKeypadProtocol.h>
#import <zVideoUIBridge/IZMGRWelcomeMgr.h>
#import <zVideoUIBridge/IZMCountDownMgr.h>
#import <zVideoUIBridge/IZMIncomingStreamMgr.h>
#import <zVideoUIBridge/IZMLeaveMeetingMgr.h>
#import <zVideoUIBridge/IZMLipsyncMgr.h>
#import <zVideoUIBridge/IZMMainUIMgr.h>
#import <zVideoUIBridge/IZMMTAIAccessibleMgr.h>
#import <zVideoUIBridge/IZMMTArchiveMgr.h>
#import <zVideoUIBridge/IZMMTAudioCompanionMgr.h>
#import <zVideoUIBridge/IZMMTAudioControlMgr.h>
#import <zVideoUIBridge/IZMMTAudioDeviceTester.h>
#import <zVideoUIBridge/IZMMTAudioMgr.h>
#import <zVideoUIBridge/IZMMTAudioUIMgr.h>
#import <zVideoUIBridge/IZMMTBillingMgr.h>
#import <zVideoUIBridge/IZMMTBillingNoticeMgr.h>
//#import <zVideoUIBridge/IZMMTBOControlMgr.h>
#import <zVideoUIBridge/IZMMTChatMgr.h>
#import <zVideoUIBridge/IZMMTClinicalNoteMgr.h>
#import <zVideoUIBridge/IZPConfInfoViewController.h>
#import <zVideoUIBridge/IZMMTClipsShareMgr.h>
#import <zVideoUIBridge/IZMMTCoachMarkMgr.h>
#import <zVideoUIBridge/IZMMTCompanionZEMgr.h>
#import <zVideoUIBridge/IZMMTCustomViewMgr.h>
#import <zVideoUIBridge/IZMMTDynamicViewMgr.h>
#import <zVideoUIBridge/IZMMTFallbackMgr.h>
#import <zVideoUIBridge/IZMMTGalleryPlusMgr.h>
#import <zVideoUIBridge/IZMMTWebAgentMgr.h>
#import <zVideoUIBridge/IZMMTGroupMgr.h>
#import <zVideoUIBridge/IZMMTImprovedCompanionMgr.h>
#import <zVideoUIBridge/IZMMTIQMgr.h>
#import <zVideoUIBridge/IZMAICPlusMgr.h>
//#import <zVideoUIBridge/IZMMTMediaStreamMgr.h>
#import <zVideoUIBridge/IZMMTMiniViewMgr.h>
//#import <zVideoUIBridge/IZMMTMultiShareRequestMgr.h>
#import <zVideoUIBridge/IZMMTMyNotesMgr.h>
#import <zVideoUIBridge/IZMMTNewMeetingInfoMgr.h>
#import <zVideoUIBridge/IZMMTNotesMgr.h>
#import <zVideoUIBridge/IZMMTPinVideoMgr.h>
#import <zVideoUIBridge/IZMMTPlistMgr.h>
//#import <zVideoUIBridge/IZMMTPollingMgr.h>
#import <zVideoUIBridge/IZMMTProctoringModeMgr.h>
#import <zVideoUIBridge/IZMMTQAMgr.h>
//#import <zVideoUIBridge/IZMMTScreenResolutionMgr.h>
#import <zVideoUIBridge/IZMMTSessionLifeMgr.h>
#import <zVideoUIBridge/IZMMTShareViewMgr.h>
#import <zVideoUIBridge/IZMMTShortcutMgr.h>
//#import <zVideoUIBridge/IZMMTSimuliveMgr.h>
#import <zVideoUIBridge/IZMMTSimuliveViewMgr.h>
//#import <zVideoUIBridge/IZMMTStudioMgr.h>
#import <zVideoUIBridge/IZMMTToastMgr.h>
#import <zVideoUIBridge/IZMMTToolbarMgr.h>
#import <zVideoUIBridge/IZMMTVcardMgr.h>
#import <zVideoUIBridge/IZMMTVideoLayoutMgr.h>
#import <zVideoUIBridge/IZMMTVideoMgr.h>
#import <zVideoUIBridge/IZMMTVoiceTranslationMgr.h>
#import <zVideoUIBridge/IZMMTVideoRenderTranslatingTagView.h>
#import <zVideoUIBridge/IZMMTWaitingViewMgr.h>
#import <zVideoUIBridge/IZMMTWallViewMgr.h>
#import <zVideoUIBridge/IZMMTWhiteboardMgr.h>
#import <zVideoUIBridge/IZMMTWizardMgr.h>
#import <zVideoUIBridge/IZMMTZZHostMgr.h>
//#import <zVideoUIBridge/IZMPostMeetingMgr.h>
#import <zVideoUIBridge/IZMRecordMgr.h>
#import <zVideoUIBridge/IZMMTRecordingLayoutAdapter.h>
#import <zVideoUIBridge/ZMMTRecordEventProtocol.h>
#import <zVideoUIBridge/IZMShareMgr.h>
#import <zVideoUIBridge/IZMMTTopRightBarMenuHelper.h>
#import <zVideoUIBridge/ZMToolSuiteVideoUIProtocol.h>
#import <zVideoUIBridge/IZMMTSelectShareMgr.h>
#import <zVideoUIBridge/IZMSummaryMgr.h>
#import <zVideoUIBridge/IZMMTAlertMgr.h>
#import <zVideoUIBridge/IZPConfLayoutMgr.h>
#import <zVideoUIBridge/IZPConfUIMgr.h>
// Shared/Interpretation
#import <zVideoUIBridge/IZMMTInterpretationMgr.h>
#import <zVideoUIBridge/IZMMTSignInterpretVideoMgr.h>

// MARK: - Protocol
//#import <zVideoUIBridge/IZMFitMenuHelper.h>
//#import <zVideoUIBridge/IZMMEventTrackerProtocol.h>
//#import <zVideoUIBridge/IZMMTAnnotationEventProtocol.h>
//#import <zVideoUIBridge/IZMMTStudioHelper.h>
#import <zVideoUIBridge/IZMMTUserStatusProtocol.h>
//#import <zVideoUIBridge/IZMMTVideoCellView.h>
#import <zVideoUIBridge/IZMMTVideoContentProtocol.h>
#import <zVideoUIBridge/IZMThumbnailVideoCellView.h>
#import <zVideoUIBridge/ZMMTAvatarProtocol.h>
#import <zVideoUIBridge/ZMMTConfStatusProtocol.h>
#import <zVideoUIBridge/ZMMTWebAgentProtocol.h>
//#import <zVideoUIBridge/ZMMTGalleryPlusUpdateProtocol.h>
#import <zVideoUIBridge/ZMMTModuleProtocol.h>
#import <zVideoUIBridge/ZMMTOnlineBusinessProtocol.h>
#import <zVideoUIBridge/ZMMTSettingProtocol.h>
#import <zVideoUIBridge/ZMMTShareStatusProtocol.h>
//#import <zVideoUIBridge/ZMMTToolbarTipEventsProtocol.h>
//#import <zVideoUIBridge/ZMMTUIModuleDelegate.h>
//#import <zVideoUIBridge/ZMMTUniversalUIProtocol.h>
#import <zVideoUIBridge/ZMTopbarStatusPortocol.h>
#ifdef __cplusplus
#import <zVideoUIBridge/IZMMTPolicyUpdateProtocol.h>
#import <zVideoUIBridge/IZMMTEventV2Tracker.h>
#endif

// MARK: - Model
//#import <zVideoUIBridge/IZMMTProductionStudioViewController.h>
#import <zVideoUIBridge/IZMMTSharingViewController.h>
#import <zVideoUIBridge/IZMMTVideoRenderView.h>
#import <zVideoUIBridge/IZMMTVideoRenderViewFactory.h>

#endif // __OBJC__

#endif // !ZMVideoUIBridgeProtocol_h

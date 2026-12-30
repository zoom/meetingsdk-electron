//
//  VideoUIBridge.h
//  VideoUIBridge
//
//  Created by geno.chen on 2022/6/17.
//

#import <Foundation/Foundation.h>

//! Project version number for VideoUIBridge.
FOUNDATION_EXPORT double VideoUIBridgeVersionNumber;

//! Project version string for VideoUIBridge.
FOUNDATION_EXPORT const unsigned char VideoUIBridgeVersionString[];

// In this header, you should import all the public headers of your framework using statements like #import <VideoUIBridge/PublicHeader.h>

#ifdef __OBJC__

// C++ headers are guarded by __cplusplus below, so the plain-ObjC module build cannot see them.
#pragma clang diagnostic ignored "-Wincomplete-umbrella"

#import <zVideoUIBridge/ZMUIConstants.h>
#import <zVideoUIBridge/ZPConfConstants.h>
#import <zVideoUIBridge/ZMMTViewType.h>
#import <zVideoUIBridge/ZMMTTransitionModel.h>
#import <zVideoUIBridge/ZMConfSession.h>
#import <zVideoUIBridge/ZMMTSessionManager.h>
#import <zVideoUIBridge/ZMHelperMgr.h>
#import <zVideoUIBridge/ZMBaseHelper.h>
#import <zVideoUIBridge/ZMMTAudioHelper.h>
#import <zVideoUIBridge/ZMMTConstants.h>
#import <zVideoUIBridge/ZMNsMenu.h>
#import <zVideoUIBridge/ZMConfAPI.h>
#import <zVideoUIBridge/ZMMTInterpretHelper.h>
#import <zVideoUIBridge/ZMMTVoiceTranslationHelper.h>
#import <zVideoUIBridge/ZMIQConstant.h>
#import <zVideoUIBridge/ZMMTQueriesHelper.h>
#import <zVideoUIBridge/ZMQuerySettingOptions.h>
#import <zVideoUIBridge/ZMAIDynamicNotifier.h>
#import <zVideoUIBridge/ZMMTDynamicLayoutModel.h>
#import <zVideoUIBridge/ZMMTCustomRecordingInfo.h>
#import <zVideoUIBridge/ZMRecordPermissionReq.h>
#import <zVideoUIBridge/ZMMTMeetingInfoHelper.h>
#import <zVideoUIBridge/ZMMTClinicalNoteHelper.h>
#import <zVideoUIBridge/ZMDocHelper.h>
#import <zVideoUIBridge/ZMMTDocSharePickerRecentFileItem.h>
#import <zVideoUIBridge/ZMMTDocShareDashboardOptions.h>
#import <zVideoUIBridge/ZMMTDocSharePickerEmptyStateStrings.h>
#import <zVideoUIBridge/ZMShareSelectFileListItemType.h>
#import <zVideoUIBridge/IZMShareSelectFileListItem.h>
#import <zVideoUIBridge/ZMShareSelectFileListImportedItem.h>
#import <zVideoUIBridge/IZMMTShareSelectFileListMgr.h>

#import <zVideoUIBridge/NSView+ZmmtKit.h>
#import <zVideoUIBridge/NSWindow+ZmmtKit.h>
#import <zVideoUIBridge/NSColor+ZmmtKit.h>
#import <zVideoUIBridge/NSString+ZmmtKit.h>
#import <zVideoUIBridge/NSAppearance+ZmmtKit.h>
#import <zVideoUIBridge/NSMutableArray+ZMUserHelper.h>
#import <zVideoUIBridge/NSAppearance+ZmmtKit.h>
#import <zVideoUIBridge/ZMMacroForSwift.h>
// Universal UI
#import <zVideoUIBridge/ZMMTAudioUUIHelper.h>

// CommonUI

#import <zVideoUIBridge/ZMMTTheme.h>
#import <zVideoUIBridge/ZMMTToolbarTheme.h>
#import <zVideoUIBridge/ZMMTToolbarDefinations.h>
#import <zVideoUIBridge/ZMMTVideoTheme.h>
#import <zVideoUIBridge/ZMMTSidePanelTheme.h>
#import <zVideoUIBridge/ZMMTNavigationTheme.h>
#import <zVideoUIBridge/ZMToolbarButton.h>
#import <zVideoUIBridge/ZMFitToolbarButton.h>
#import <zVideoUIBridge/ZMToolbarMoreMenuItemData.h>
#import <zVideoUIBridge/ZMMTToolbarConstants.h>
#import <zVideoUIBridge/ZMToolBarComponent.h>


#import <zVideoUIBridge/ZMMenu.h>
#import <zVideoUIBridge/ZMMenuItem.h>
#import <zVideoUIBridge/ZMMenuWindow.h>
#import <zVideoUIBridge/ZMMTCheckboxItemView.h>
#import <zVideoUIBridge/ZMMTSwitchItemView.h>

#import <zVideoUIBridge/ZMCCSubtitlesContainer.h>

#import <zVideoUIBridge/ZMMTBaseVideoCellView.h>
#import <zVideoUIBridge/ZMMTRender.h>

#import <zVideoUIBridge/ZMMTThumbnailView.h>
#import <zVideoUIBridge/ZMMTPageVideoView.h>
#import <zVideoUIBridge/ZMMTPaginationWrapper.h>

#import <zVideoUIBridge/ZMMTViewMgr.h>
#import <zVideoUIBridge/ZMMTBaseViewController.h>
#import <zVideoUIBridge/ZMMTBaseView.h>
#import <zVideoUIBridge/ZMMTTrackingView.h>

#import <zVideoUIBridge/ZMMTVideoView.h>
#import <zVideoUIBridge/ZMMTVideoViewController.h>
#import <zVideoUIBridge/ZMMTVideoViewMgr.h>

#import <zVideoUIBridge/ZMMTGridView.h>
#import <zVideoUIBridge/ZMMTGridCellView.h>
#import <zVideoUIBridge/ZMMTGridDragView.h>

#import <zVideoUIBridge/ZMTimerMgr.h>
#import <zVideoUIBridge/ZMLegacyBOHelper.h>

#import <zVideoUIBridge/ZMGuideHelpButton.h>
#import <zVideoUIBridge/ZMMTImageView.h>
#import <zVideoUIBridge/ZMPlistImageView.h>
#import <zVideoUIBridge/ZMFloatOutlineView.h>
#import <zVideoUIBridge/ZMBOBroadcastVioceButton.h>
#import <zVideoUIBridge/ZMMTAvatarViewProtocol.h>
#import <zVideoUIBridge/ZMMTAvatarView.h>
#import <zVideoUIBridge/ZMMTLoadingView.h>
#import <zVideoUIBridge/ZMPlistTextField.h>
#import <zVideoUIBridge/ZMMTCustomTextView.h>

#import <zVideoUIBridge/ZPConfEventHandler.h>
#import <zVideoUIBridge/ZMFloatThumbnailHelper.h>

//Session&helper
#ifdef __cplusplus
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wignored-attributes"
#import <zVideoApp/CmmConfAPI.h>
#import <zVideoApp/CmmShareAPI.h>
#import <zVideoUIBridge/ZMConfCallbackDispatcherHelper.h>
#import <zVideoUIBridge/ZMConfHelper.h>
#import <zVideoUIBridge/ZMMTSessionObject.h>
#import <zVideoUIBridge/ZMUser+NameTag.h>
#import <zVideoUIBridge/ZMUser+SmartTag.h>
#import <zVideoUIBridge/ZMUser+AppTag.h>
#import <zVideoUIBridge/ZMShareSource.h>
#import <zVideoUIBridge/ZMSharePort.h>
#import <zVideoUIBridge/ZMRecordHelper.h>
#import <zVideoUIBridge/ZMVideoHelper.h>
#import <zVideoUIBridge/ZMBOHelper.h>
#import <zVideoUIBridge/ZMMTClipsHelper.h>
#import <zVideoUIBridge/IZMMTStudioHelper.h>
#import <zVideoUIBridge/ZMMTCallCenter.h>
#import <zVideoUIBridge/ZMPBOHelper.h>
#import <zVideoUIBridge/ZMMTRosterList.h>
#import <zVideoUIBridge/ZMPBOUserModel.h>
#import <zVideoUIBridge/ZMMTReactionHelper.h>
#import <zVideoUIBridge/ZMMTShareHelper.h>
#import <zVideoUIBridge/ZMMTRemoteControlHelper.h>
#import <zVideoUIBridge/ZMMTSlideControlHelper.h>
#import <zVideoUIBridge/ZMMTAnnotationHelper.h>
#import <zVideoUIBridge/ZMMTSummaryHelper.h>
#import <zVideoUIBridge/ZMMTCameraControlHelper.h>
#import <zVideoUIBridge/ZMMEventTracker.h>
#import <zVideoUIBridge/ZMMTUniversalUIProtocol.h>
#import <zVideoUIBridge/ZMMTQAStatusProtocol.h>
#import <zVideoUIBridge/IZMMTLiveStreamMgr.h>
#import <zVideoUIBridge/IZMMTMediaStreamDisclaimerMgr.h>
#import <zVideoUIBridge/IZMMTMediaStreamMgr.h>
#import <zVideoUIBridge/IZMMTBOControlMgr.h>
#import <zVideoUIBridge/IZMMTBOBroadcastVoiceMgr.h>
#import <zVideoUIBridge/IZMPBOControlMgr.h>
#import <zVideoUIBridge/IZMBreakoutRoomMgr.h>
#import <zVideoUIBridge/IZMBSScreenViewController.h>
#import <zVideoUIBridge/IZMMTSideBySideSplitDivider.h>
#import <zVideoUIBridge/IZMMTTabBarViewController.h>
#import <zVideoUIBridge/IZMMTTransitionViewController.h>
#import <zVideoUIBridge/IZMMTVideoTitlebarController.h>
#import <zVideoUIBridge/IZMPBOMgr.h>
#import <zVideoUIBridge/IZPConfToolbarTipsMgr.h>
#import <zVideoUIBridge/ZMMultiConfEventDelegate.h>
#import <zVideoUIBridge/IZMMTMultiShareRequestMgr.h>
#import <zVideoUIBridge/IZMMTStudioMgr.h>
#import <zVideoUIBridge/IZMFitMenuHelper.h>
#import <zVideoUIBridge/IZMMTVideoCellView.h>
#import <zVideoUIBridge/IZMMTProductionStudioViewController.h>
#import <zVideoUIBridge/IZMMTEventV2Tracker.h>
#import <zVideoUIBridge/IZMMTSimuliveMgr.h>
#import <zVideoUIBridge/IZMMTCameraControlMgr.h>
#import <zVideoUIBridge/IZMMTCertificationsMgr.h>
#import <zVideoUIBridge/ZMMTUIModuleDelegate.h>
#import <zVideoUIBridge/IZMMEventTrackerProtocol.h>
#import <zVideoUIBridge/ZMFloatWallViewHelper.h>
#pragma clang diagnostic pop
#endif

#import <zVideoUIBridge/ZMMTEventV2Tracker.h>

#import <zVideoUIBridge/ZMUser.h>
#import <zVideoUIBridge/ZMUser+Clips.h>
#import <zVideoUIBridge/IZMMTPinVideoMgr.h>
#import <zVideoUIBridge/ZMMTConfigHelper.h>
#import <zVideoUIBridge/ZPConfHelper.h>
#import <zVideoUIBridge/ZMAvatarHelper.h>
#import <zVideoUIBridge/ZMDeepfakeHelper.h>
#import <zVideoUIBridge/ZMShareSource.h>
#import <zVideoUIBridge/IZMMTShareViewMgr.h>
#import <zVideoUIBridge/IZMMTShareTabSpotlightMgr.h>
#import <zVideoUIBridge/IZMMTTabBarService.h>
#import <zVideoUIBridge/IZMMTSharingViewController.h>
#import <zVideoUIBridge/ZMMTUserHelper.h>
#import <zVideoUIBridge/ZMMTArchiveHelper.h>
#import <zVideoUIBridge/ZMMTGRHelper.h>
#import <zVideoUIBridge/ZMMTOnlineBusinessHelper.h>
#import <zVideoUIBridge/ZMMTAlertPanel.h>
#import <zVideoUIBridge/ZMMTWindow.h>
#import <zVideoUIBridge/ZMMTSidePanel.h>
#import <zVideoUIBridge/ZMMTSidePanelItem.h>

//protocols
#import <zVideoUIBridge/ZMSTVirtualEffectsEventProtocol.h>
#import <zVideoUIBridge/IZPConfUIMgr.h>
#import <zVideoUIBridge/IZMMTVideoUIEx.h>
#import <zVideoUIBridge/IZMMainUIMgr.h>
#import <zVideoUIBridge/ZMMTModuleProtocol.h>
#import <zVideoUIBridge/IZMMTSessionLifeMgr.h>
#import <zVideoUIBridge/ZMMTConfStatusProtocol.h>
#import <zVideoUIBridge/IZMMTUserStatusProtocol.h>
#import <zVideoUIBridge/IZMMTInterpretationMgr.h>
#import <zVideoUIBridge/IZMMTSignInterpretVideoMgr.h>
#import <zVideoUIBridge/IZMMTWallViewMgr.h>
#import <zVideoUIBridge/IZMMTDynamicViewMgr.h>
#import <zVideoUIBridge/IZMMTGroupMgr.h>
#import <zVideoUIBridge/IZMMTVideoMgr.h>
#import <zVideoUIBridge/IZMMTWindowModeMgr.h>
#import <zVideoUIBridge/IZMMTPlistMgr.h>
#import <zVideoUIBridge/IZMMTWhiteboardMgr.h>
#import <zVideoUIBridge/IZMMTNotesMgr.h>
#import <zVideoUIBridge/IZMMTClipsShareMgr.h>
#import <zVideoUIBridge/IZMMTCustomViewMgr.h>
#import <zVideoUIBridge/IZMMTCustomSharePort.h>
#import <zVideoUIBridge/IZPConfLayoutMgr.h>
#import <zVideoUIBridge/IZMMTMergeMgr.h>
#import <zVideoUIBridge/IZMMTVideoContentProtocol.h>
#import <zVideoUIBridge/ZMMTShareStatusProtocol.h>
#import <zVideoUIBridge/IZMMTProctoringSharingMainView.h>
#import <zVideoUIBridge/IZMMTProctoringSideBySideSharingViewController.h>
#import <zVideoUIBridge/IZMMTProctoringModeMgr.h>
#import <zVideoUIBridge/IZMMTChatMgr.h>
#import <zVideoUIBridge/IZMMTQAMgr.h>
#import <zVideoUIBridge/IZMMTSimuliveViewMgr.h>
#import <zVideoUIBridge/IZMMTPracticeMgr.h>
#import <zVideoUIBridge/IZMMTBillingMgr.h>
#import <zVideoUIBridge/IZMMTIQMgr.h>
#import <zVideoUIBridge/IZMAICPlusMgr.h>
#import <zVideoUIBridge/ZMMTAicStatusProtocol.h>
#import <zVideoUIBridge/IZMMTCompanionZEMgr.h>
#import <zVideoUIBridge/IZMBandWidthLimitMgr.h>
#import <zVideoUIBridge/IZMClosedCaptionMgr.h>
#import <zVideoUIBridge/IZMMTBreakoutSessionMgr.h>
#import <zVideoUIBridge/IZMMTCCEventProtocol.h>
#import <zVideoUIBridge/IZMMTDisclaimerMgr.h>
#import <zVideoUIBridge/IZMAIMgr.h>
#import <zVideoUIBridge/IZMMTTranscriptMgr.h>
#import <zVideoUIBridge/IZMMTStudioRecordingMgr.h>
#import <zVideoUIBridge/IZMConfReactionsMgr.h>
#import <zVideoUIBridge/IZMMTClinicalNoteMgr.h>
#import <zVideoUIBridge/IZMMTAlertMgr.h>
#import <zVideoUIBridge/IZMAppSignalMgr.h>
#import <zVideoUIBridge/IZMFilePickerAppMgr.h>
#import <zVideoUIBridge/IZMGRMgr.h>
#import <zVideoUIBridge/IZMRemainTimeView.h>
#import <zVideoUIBridge/IZMDialInPadMgr.h>
#import <zVideoUIBridge/ZMInviteDialKeypadProtocol.h>
#import <zVideoUIBridge/IZMGRWelcomeMgr.h>
#import <zVideoUIBridge/IZMCountDownMgr.h>
#import <zVideoUIBridge/IZMIncomingStreamMgr.h>
#import <zVideoUIBridge/IZMMTTransitionMgr.h>
#import <zVideoUIBridge/IZMMTSidePanelMgr.h>
#import <zVideoUIBridge/ZMMTAvatarProtocol.h>
#import <zVideoUIBridge/IZMMTNewMeetingInfoMgr.h>
#import <zVideoUIBridge/IZMMTDocMgr.h>
#import <zVideoUIBridge/ZMMTBaseView.h>
#import <zVideoUIBridge/IZMMTVoiceTranslationMgr.h>
#import <zVideoUIBridge/IZMMTVideoRenderTranslatingTagView.h>
#import <zVideoUIBridge/IZMMTMyNotesMgr.h>
#import <zVideoUIBridge/IZMMTToastMgr.h>
#import <zVideoUIBridge/IZMMTAWDLNoticeMgr.h>
#import <zVideoUIBridge/ZMMTWindow.h>
#import <zVideoUIBridge/IZMMTWizardMgr.h>
#import <zVideoUIBridge/ZMMTOnlineBusinessProtocol.h>
#import <zVideoUIBridge/ZMMTSettingProtocol.h>
#import <zVideoUIBridge/IZMMTShortcutMgr.h>
#import <zVideoUIBridge/IZMMTSidecarMgr.h>
#import <zVideoUIBridge/IZMMTZZHostMgr.h>
#import <zVideoUIBridge/IZMLeaveMeetingMgr.h>
#import <zVideoUIBridge/IZMAuxUIMgr.h>
#import <zVideoUIBridge/IZMMTTabBarMgr.h>
#import <zVideoUIBridge/IZMMTMeetingInfoMgr.h>
#import <zVideoUIBridge/IZMBRTransformMgr.h>
#import <zVideoUIBridge/ZMMTShareViewStatusProtocol.h>
#import <zVideoUIBridge/ZMToolSuiteVideoUIEventProtocol.h>
#import <zVideoUIBridge/IZMBackStageViewMgr.h>
#import <zVideoUIBridge/IZMMTCompanionMgr.h>
#import <zVideoUIBridge/IZMMTActiveVideoMgr.h>
#import <zVideoUIBridge/IZMMTAvatarViewMgr.h>
#import <zVideoUIBridge/IZMMTAudioDeviceTester.h>
#import <zVideoUIBridge/IZMMTAudioMgr.h>
#import <zVideoUIBridge/IZMLipsyncMgr.h>
#import <zVideoUIBridge/IZMMTAIAccessibleMgr.h>
#import <zVideoUIBridge/IZMMTArchiveMgr.h>
#import <zVideoUIBridge/IZMMTVideoLayoutMgr.h>
#import <zVideoUIBridge/IZMMTMiniViewMgr.h>
#import <zVideoUIBridge/IZMMTWaitingViewMgr.h>
#import <zVideoUIBridge/IZMMTVcardMgr.h>
#import <zVideoUIBridge/IZMMTBillingNoticeMgr.h>
#import <zVideoUIBridge/IZMMTServiceHubMgr.h>
#import <zVideoUIBridge/IZMMTCoachMarkMgr.h>
#import <zVideoUIBridge/IZMMTFallbackMgr.h>
#import <zVideoUIBridge/IZMMTAudioUIMgr.h>
#import <zVideoUIBridge/IZMMTAudioControlMgr.h>
#import <zVideoUIBridge/IZMShareMgr.h>
#import <zVideoUIBridge/IZMMTShareSlideMgr.h>
#import <zVideoUIBridge/IZMMTSendSlideViewMgr.h>
#import <zVideoUIBridge/ZMShareSendingLayoutsOptions.h>
#import <zVideoUIBridge/IZMMTTopRightBarMenuHelper.h>
#import <zVideoUIBridge/ZMToolSuiteVideoUIProtocol.h>
#import <zVideoUIBridge/IZMMTSelectShareMgr.h>
#import <zVideoUIBridge/IZMSecurityReportMgr.h>
#import <zVideoUIBridge/IZMRecordMgr.h>
#import <zVideoUIBridge/IZMMTRecordingLayoutAdapter.h>
#import <zVideoUIBridge/ZMInfoMenuView.h>
#import <zVideoUIBridge/ZMRecordPermissionReq.h>
#import <zVideoUIBridge/ZMConfSharingRecordingInfo.h>
#import <zVideoUIBridge/ZMMTRecordEventProtocol.h>
#import <zVideoUIBridge/IZMMTAudioCompanionMgr.h>
#import <zVideoUIBridge/IZMMTDeepfakeMgr.h>
#import <zVideoUIBridge/IZMSummaryMgr.h>
#import <zVideoUIBridge/IZMMTImprovedCompanionMgr.h>
#import <zVideoUIBridge/IZMMTToolbarMgr.h>
#import <zVideoUIBridge/IZMConfTipMgr.h>
#import <zVideoUIBridge/IZMMTHostToolMgr.h>
#import <zVideoUIBridge/IZMMTSettingMgr.h>
#import <zVideoUIBridge/IZMMTTopBarMgr.h>
#import <zVideoUIBridge/IZMMTTimerBtnController.h>
#import <zVideoUIBridge/IZMMTBillingBtnController.h>
#import <zVideoUIBridge/IZMLiveStreamIndicatorView.h>
#import <zVideoUIBridge/IZMMTTimerMenuMgr.h>
#import <zVideoUIBridge/IZMTopbarAIConfigMgr.h>
#import <zVideoUIBridge/ZMMeetingWindowUtilProtocol.h>
#import <zVideoUIBridge/ZMInfoHelpButton.h>
#import <zVideoUIBridge/ZMTopbarBaseItem.h>
#import <zVideoUIBridge/ZMMTFlowView.h>
#import <zVideoUIBridge/ZMMTFlowViewItem.h>
#import <zVideoUIBridge/IZMSDKFeaturesMgr.h>
#import <zVideoUIBridge/IZMSelfViewMiniViewMgr.h>
#import <zVideoUIBridge/IZMFloatingVideoMgr.h>
// Video Render View Protocol (for StudioUI usage)
#import <zVideoUIBridge/IZMMTVideoRenderView.h>
#import <zVideoUIBridge/IZMMTVideoRenderViewFactory.h>
#import <zVideoUIBridge/IZMMTFeedbackCountView.h>
#import <zVideoUIBridge/IZMMTThemeMgr.h>
#import <zVideoUIBridge/IZMAvatarMgr.h>
#import <zVideoUIBridge/IZMMTStatusBarMgr.h>
#import <zVideoUIBridge/IZMMTDirectShareStateMirror.h>
// Share render stack (moved from VideoUI/Share/Render)
#import <zVideoUIBridge/ZPConfSharingView.h>
#import <zVideoUIBridge/ZPConfSharingMainView.h>
#import <zVideoUIBridge/ZPConfSharingScrollView.h>
#import <zVideoUIBridge/ZPConfSharingContent.h>
#import <zVideoUIBridge/ZMConfSharingViewControllerBase.h>
#import <zVideoUIBridge/ZMConfSharingControlBarView.h>
#import <zVideoUIBridge/ZMConfSharingDecorativeView.h>
#import <zVideoUIBridge/ZMConfWaterMarkView.h>
#import <zVideoUIBridge/ZMMTSharingVideoCellView.h>
#import <zVideoUIBridge/ZPStartViewSharingIndicator.h>
#import <zVideoUIBridge/ZMRemoteControlSendMgr.h>
#import <zVideoUIBridge/ZMRemoteSupportSendOperateMgr.h>

// Video Cell View Protocols
#import <zVideoUIBridge/IZMThumbnailVideoCellView.h>

#ifdef __cplusplus
#import <zVideoUIBridge/ZMAnnoAttendeeMgr.h>
#import <zVideoUIBridge/IZMMTPolicyUpdateProtocol.h>
#import <zVideoUIBridge/IZMMTCCChangeLanguageView.h>
#import <zVideoUIBridge/IZMMTGiftMgr.h>
#import <zVideoUIBridge/IZMMTJoinMeetingMgr.h>
#import <zVideoUIBridge/ZMClinicalNoteInfo.h>
#import <zVideoUIBridge/ZMConfBaseSinkAdapter.h>
#import <zVideoUIBridge/ZMDocShareSource.h>
#import <zVideoUIBridge/ZMIQMeetingPrompt.h>
#import <zVideoUIBridge/ZMInterpretLanguage.h>
#import <zVideoUIBridge/ZMInterpreter.h>
#import <zVideoUIBridge/ZMMediaStreamServer.h>
#import <zVideoUIBridge/ZMMTAudioCompanionModel.h>
#import <zVideoUIBridge/ZMMTBOBroadcastVioceButton.h>
#import <zVideoUIBridge/ZMMTBORoomModel.h>
#import <zVideoUIBridge/ZMMTChatHelper.h>
#import <zVideoUIBridge/ZMMTCoachMarkHelper.h>
#import <zVideoUIBridge/ZMMTConfInstSink.h>
#import <zVideoUIBridge/ZMMTConfMgrEventSink.h>
#import <zVideoUIBridge/ZMMTConfUniversalUISink.h>
#import <zVideoUIBridge/ZMMTDeviceUISink.h>
#import <zVideoUIBridge/ZMMTDisclaimerSink.h>
#import <zVideoUIBridge/ZMMTDisclaimerStringSink.h>
#import <zVideoUIBridge/ZMMTFeatureMgrSink.h>
#import <zVideoUIBridge/ZMMTNewTranscriptHelper.h>
#import <zVideoUIBridge/ZMMTPageButton.h>
#import <zVideoUIBridge/ZMMTRemoteSupportHelper.h>
#import <zVideoUIBridge/ZMMTRenderInfoView.h>
#import <zVideoUIBridge/ZMMTShareWatermarkOption.h>
#import <zVideoUIBridge/ZMMTTransitionMgr.h>
#import <zVideoUIBridge/ZMMTVideoPlayControl.h>
#import <zVideoUIBridge/ZMMTVideoRender.h>
#import <zVideoUIBridge/ZMMainConfDispatcherSinkAdapter.h>
#import <zVideoUIBridge/ZMPBORoomModel.h>
#import <zVideoUIBridge/ZMPollingProtocol.h>
#import <zVideoUIBridge/ZMQueryResponse.h>
#import <zVideoUIBridge/ZMShareZoomWindowsOptions.h>
#import <zVideoUIBridge/ZMTipNotificationMgr.h>
#import <zVideoUIBridge/ZMTipPanel.h>
#import <zVideoUIBridge/ZMUser+ContactJid.h>
#import <zVideoUIBridge/ZMChatUIInterfaceProtocol.h>
#endif//__cplusplus
#import <zVideoUIBridge/ZMTopbarStatusPortocol.h>

//Protocols - Shared (ObjC safe)
#import <zVideoUIBridge/IZMMTPollingMgr.h>
#import <zVideoUIBridge/IZMMTGalleryPlusMgr.h>
#import <zVideoUIBridge/IZMMTWebAgentMgr.h>
#import <zVideoUIBridge/IZMLiveStreamToLobbyMgr.h>
#import <zVideoUIBridge/IZMFeatureInitiator.h>
#import <zVideoUIBridge/IZMFitMgr.h>
#import <zVideoUIBridge/IZMFitBar.h>
#import <zVideoUIBridge/IZMMTScreenResolutionMgr.h>
#import <zVideoUIBridge/IZMMTZrcMgr.h>

//Protocols - Protocol (ObjC safe)
#import <zVideoUIBridge/IZMExtendMeetingMgr.h>
#import <zVideoUIBridge/IZMMTAnnotationEventProtocol.h>
#import <zVideoUIBridge/ZMMTAudioProfileStatusProtocol.h>
#import <zVideoUIBridge/ZMMTGalleryPlusUpdateProtocol.h>
#import <zVideoUIBridge/ZMMTWebAgentProtocol.h>
#import <zVideoUIBridge/ZMMTToolbarTipEventsProtocol.h>
#import <zVideoUIBridge/ZMMTTimerAppProtocol.h>

//Protocols - Root
#import <zVideoUIBridge/ZMVideoUIBridgeProtocol.h>

//Forward Class
#import <zVideoUIBridge/ZMMTVideoCellView.h>
#endif//__OBJC__

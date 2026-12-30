//
//  IZMMTAlertMgr.h
//  VideoUI
//
//  Created by martin.yu on 9/14/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#ifndef IZMMTAlertMgr_h
#define IZMMTAlertMgr_h

@class ZMAlertPanel;

@class ZMUser;
@class ZMRecordPermissionReq;
@class ZMConfSession;

typedef void (^ZMSpotlightWarningBlock)(NSInteger action);

typedef NS_ENUM(NSUInteger, ZPStopShareType) {
    ZPStopShareTypeScreenShare = 0,
    ZPStopShareTypeClips,
    ZPStopShareTypeShareAudio,
};

NS_ASSUME_NONNULL_BEGIN

@protocol IZMMTChatMessageModel;

/**
 * @router ZMMTShared
 */
@protocol IZMMTAlertMgrEx <ZMRoutableObject>
//Help to get IZMMTAlertMgrEx Object, don't add any function
//Any function should add into IZMMTAlertMgr protocol
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTAlertMgr <ZMRoutableObject>
#ifdef __VideoUIExTarget__
@optional
#endif
//The following methods need to be implemented in ZPAlertManager.

// Match a shared common panel by business identity without exposing its private map.
- (void)showCommonAlertWithId:(nullable NSString *)identifier
                        Title:(nullable NSString *)inTitle
                      content:(NSAttributedString *)inContent
                    alertIcon:(nullable NSImage *)inImage
                     okString:(nullable NSString *)inOkString
                      okBlock:(void (^ _Nullable)(id _Nullable))okBlock
                 cancelString:(nullable NSString *)inCancelString
                  cancelBlock:(void (^ _Nullable)(id _Nullable))cancelBlock
                   baseWindow:(nullable NSWindow *)baseWindow
                   baseScreen:(nullable NSScreen *)baseScreen;
- (BOOL)isCommonAlertShowingWithBusinessIdentifier:(NSString *)businessIdentifier;
- (void)closeCommonAlertWithBusinessIdentifier:(NSString *)businessIdentifier;

- (void)showAllowSignLanguageInterpreterToTalkAlert;
- (void)closeAllowSignLanguageInterpreterToTalkAlert;

- (void)showZECompanionInterpretationEnableStreamAlertConfirmBlock:(void (^)(void))confirmAction;

- (void)showArchiveAlert;
- (void)closeArchiveAlert;
- (void)showArchiveFailedAlert;
- (void)closeArchiveFailedAlert;

- (ZMAlertPanel *_Nullable)alertPanelWithIdentifier:(nullable NSString *)identifier makeIfNecessary:(BOOL)makeIfNecessary;
- (void)closeAlertPanelWithIdentifier:(nullable NSString *)identifier;

// Shared rendering for core share guards and Ex whiteboard entry points.
- (void)showWhiteboardAlert:(NSString *)content
                    moreURL:(nullable NSURL *)moreURL
             continueAction:(nullable dispatch_block_t)continueAction
               cancelAction:(nullable dispatch_block_t)cancelAction;
- (void)updateWhiteboardAlertParam:(NSDictionary *)param;

- (void)showWhiteboardBlockShareAlert;
- (void)showWhiteboardBlockGeneralAlertWithContinueAction:(nullable dispatch_block_t)continueAction
                                             cancelAction:(nullable dispatch_block_t)cancelAction;

//ZOOM-267228

//ZOOM-524148

- (void)showLivestreamedOnNDIAlertIfNeeded;

- (void)showAudioDeviceErrorAlert:(NSString*)tipString;
- (void)closeAudioDeviceErrorAlert;
- (void)showCoreAudioErrorAlert;


- (void)showForbidUnmuteAudioWhenAudioSharingAlert;

- (void)showBindAudioBeforRaiseHandAlert;

- (void)showBestLayoutConfirmationAlert;
- (void)closeBestLayoutConfirmationAlert;

- (void)autoCloseAttendeePromotedToPanelistAlert;

#pragma mark - share screen

#pragma mark - Simple Alert
- (void)showNormalAlertWithString:(NSString *)inString;

// Closed caption / live transcript alerts

#pragma mark - Remote Support

#pragma mark - Remote Control

- (void)showAccessibilityPrivilegeGrantAlert;

#pragma mark - Audio Echo Dialog (ZOOM-1119777)
- (void)showAudioEchoSameMeetingDialogWithConnectAction:(nullable dispatch_block_t)connectAction
                                       useComputerAction:(nullable dispatch_block_t)useComputerAction
                                          dismissAction:(nullable dispatch_block_t)dismissAction;
- (void)showAudioEchoGeneralDialogWithUseComputerAction:(nullable dispatch_block_t)useComputerAction
                                              gotItAction:(nullable dispatch_block_t)gotItAction;
- (void)dismissAudioEchoDialogIfShowing;
- (void)cleanUp;
- (ZMAlertPanel*)alertPanelWithIdentifier:(NSString*)identifier;
- (void)becomeHostCoHost;//ZOOM-200525
- (void)loseHostCoHost;//ZOOM-200525
- (void)closeAllAlertForSilentMode;//ZOOM-50046
- (void)closeAllAlertForBackstageTransform;

- (void)showCloseOtherMeetingAlert;

- (void)showNoHostAlert:(int)leftTime;

- (void)showShareLockedAlert;

- (void)showShareInProgressAlert4Attendee;
- (void)showDenyGrabBOMasterShareAlert;

- (void)showBarrierShareAlert;//ZOOM-93173
- (void)closeBarrierShareAlert;//ZOOM-93173

- (void)showShareDisabledByExternalLimitAlert;
- (void)closeShareDisabledByExternalLimitAlert;
- (void)showShareStoppedByExternalLimitAlert;
- (void)closeShareStoppedByExternalLimitAlert;
- (void)showShareInProctoringModeAlert:(BOOL)hostOnly byHostAsk:(BOOL)byHostAsk confirmBlock:(void (^)(void))confirmBlock;
- (void)closeShareInProctoringModeAlert;
- (BOOL)shareInProctoringModeAlertIsShowing;
- (void)showShareBrowserClosedAlert:(BOOL)isChrome;

// Share Audio Limit Alerts
/// Show alert when webinar has reached maximum allowed share sound sessions
- (void)showShareAudioLimitReachedAlert;
- (void)closeShareAudioLimitReachedAlert;

- (void)showSuggestTeleAlertWithString:(NSString*)inString;
- (void)showMuteVoipAlertWhenAudioShareStarted;

- (void)showRequestUnmuteVideoAlertWithHost:(ZMUser *)theUser;
- (void)closeRequestUnmuteVideoAlert;

- (void)showStopOtherShareAlert:(id)attachment otherShareType:(ZPStopShareType)shareType;//ZOOM-71228
- (void)closeOtherShareAlert;

- (void)showAllowTemporaryTalkAlert;//ZOOM-267228
- (void)closeAllowTemporaryTalkAlert;//ZOOM-267228
- (void)showHostAskUnmuteAlert;//Zoom-17563
- (void)closeHostAskUnmuteAlert;//Zoom-17563

- (void)showDetectCameraErrorAlert;//ZOOM-29896
- (void)closeDetectCameraErrorAlert;//ZOOM-29896
- (void)showSharingErrorAlert:(NSInteger)errorType;//ZOOM-21795
- (void)closeSharingErrorAlert;//ZOOM-21795

#pragma mark - bindAudioBeforRaiseHandAlert
- (void)updateBindAudioBeforRaiseHandAlert;//ZOOM-42201
- (void)closeBindAudioBeforRaiseHandAlert;//ZOOM-42201
- (BOOL)isBindAduioBeforRaiseHandAlertShowed;//ZOOM-42201

- (void)showCommonAlertWithUser:(ZMUser *)inUser
                           type:(int)inType
                          title:(NSString*)inTitle
                        content:(NSAttributedString*)inContent
                      alertIcon:(NSImage*)inImage
                       okString:(NSString*)inOkString
                   cancelString:(NSString*)inCancelString;
- (void)showCommonAlertWithUserId:(int)inUserId
                             type:(int)inType
                            title:(NSString*)inTitle
                          content:(NSAttributedString*)inContent
                        alertIcon:(NSImage*)inImage
                         okString:(NSString*)inOkString
                     cancelString:(NSString*)inCancelString
                       baseWindow:(NSWindow*)baseWindow
                       baseScreen:(NSScreen*)baseScreen;//ZOOM-15291

- (void)showDeviceAuthorizedAlert:(NSString*)type;//ZOOM-57569
- (void)closeDeviceAuthorizedAlert;
- (void)showUnsupportScreenShare;//ZOOM-71228
- (void)closeUnsupportScreenShare;//ZOOM-71228
- (void)showRemindMeetingIsRecordingAlert; //ZOOM-267228
- (void)closeRemindMeetingIsRecordingAlert; //ZOOM-267228

//ZOOM-267228
//ZOOM-524148
//ZOOM-267228
- (void)showAttendeePromotedToPanelistAlert;
- (void)closeAttendeePromotedToPanelistAlert;
- (BOOL)isAttendeePromotedToPanelistAlertShowing;
- (void)resetAutoCloseAttendeePromotedToPanelistAlertTimer;
- (void)saveChangeWebinarRoleParam:(const void *)paramPtr;

//ZOOM-82229

// ZOOM-98422

//ZOOM-105449
- (void)showUnableScreenRecordingAlert;
- (void)showBrowserTabAccessibilityAlert;

// ZOOM-114475

// ZOOM-123974
- (void)showOneButtonAlertPanelWithTitle:(NSString*)title content:(NSString*)content submitTitle:(NSString *)submitTitle;

//ZOOM-118634
- (void)showRelaunchZoomAlert;

- (void)showAudioInfo:(NSString *)infoString;

//{ZOOM-212359
- (void)showReturnToMainAlert:(NSString *)infoString;
- (void)closeReturnToMainAlert;
// Share the debounced announcement between core and Ex breakout room prompts.
- (void)scheduleBOTipMessage;
- (void)showStopSharingWhenJoinBOAlertWithSessionBID:(NSString *)sessionBID
                                         sessionName:(NSString *)sessionName;
- (void)closeStopSharingWhenJoinBOAlert;

//ZOOM-212359}
- (void)showBOActivityStatusShareAlert;
- (BOOL)isBOActivityStatusShareAlertVisible;
- (void)closeBOActivityStatusShareAlert;

//ZOOM-168071
// ZOOM-461789

- (void)forceUpdateConference:(ZMConfUpdateStrategy)strategy session:(ZMConfSession*)session;

//ZOOM-261363

- (void)showWhiteboardDeferShareAlert;
/// Screen-sharing conflicts required before DocUI is loaded.
- (void)showDocDeferShareAlert:(nullable dispatch_block_t)completionHandler
                  cancelAction:(nullable dispatch_block_t)cancelAction;
- (void)showDocBlockShareAlert;
/// Rendering only; callers retain ownership of business decisions and confirmation actions.
- (void)showDocAlert:(NSString *)content
            moreURL:(nullable NSURL *)moreURL
           metadata:(nullable NSDictionary<NSString *, id> *)metadata
     continueAction:(nullable dispatch_block_t)continueAction
       cancelAction:(nullable dispatch_block_t)cancelAction;
- (void)closeDocAlert;
/// Queries do not create a panel or expose its identifier/internal button metadata.
- (nullable ZMAlertPanel *)currentDocAlertPanel;
- (BOOL)docAlertHasContinueAction;
/// Common cleanup also used by DocUI's multi-share cancellation paths.
- (void)handleDocAlertCancellation;

- (void)closeWhiteboardAlert;
- (void)closeWhiteboardAlertIfSourceChanged;
- (void)closeWhiteboardAlertIfPermissionChanged;

- (void)showForceVBUnmuteVideoAlertWithReason:(NSUInteger)reason;
- (void)showVBFailToLoadAlert;//ZOOM-278260
- (void)closeVBFailToLoadAlert;//ZOOM-278260

// ZOOM-254515
//ZOOM-273351
/// try to show NDI consent alert. If user already agree ndi or user is the host, alert will not show.

- (void)showCommonOneAlertPanel:(NSString *)message info:(NSString *)infoText;

- (void)showHasReachedMaxShareAlert;
- (void)showShareFailOfReachingMaxAlert;

- (void)zoomPhoneACRStateChange:(BOOL)ret;
- (void)showACRArchiveAlert;

- (void)showZECompanionEnableStreamAlertConfirmBlock:(void (^)(void))confirmAction;
- (void)closeZECompanionEnableStreamAlert;

- (void)showCanontShareDesktopAlertWithConfirmBlock:(void (^)(void))confirmAction;
- (void)closeCanontShareDesktopAlert;

- (void)showLeaveImprovedCompanionModeAlertWithConfirmBlock:(dispatch_block_t)confirmAction;
- (void)closeLeaveImprovedCompanionModeAlert;

//ZOOM-709617
- (void)showNewRecordingDisclaimer;

- (void)showCustomizedAIDisclamier;
- (void)closeCustomizedAIDisclamier;
- (void)updateCustomizedAIDisclamier;

#pragma mark - Breakout session alert state
- (BOOL)isReturnToMainAlertVisible;
- (BOOL)isStopSharingWhenJoinBOAlertVisible;

- (void)showCancelImportAlertWithConfirm:(void(^)(void))actionConfirm
                             actionClosed:(void(^)(void))actionClosed;
- (void)closeCancelImportAlert;

#pragma mark - Webinar broadcast / Simulive start
- (BOOL)isStartWebinarBroadcastOrSimuliveAlertShowing; //ZOOM-967444
- (void)showStartWebinarBroadcastOrSimuliveAlert;
- (void)closeStartWebinarBroadcastOrSimuliveAlert;
- (void)closeStartWebinarBroadcastAlert;
- (void)closeStartSimuliveAlert;
@optional
#ifdef __VideoUIExTarget__
@required
#endif

//The following methods need to be implemented in ZMMTAlertMgrEx.

#pragma mark - Recording, breakout invitation, remote control, whiteboard and video effects
- (void)showWhiteboardOpenAlertWithCreate:(BOOL)isCreate completion:(void (^)(void))completion;
- (BOOL)showWhiteboardOpenAlertWithCreate:(BOOL)isCreate
                               completion:(void (^)(void))completion
                             cancelAction:(nullable dispatch_block_t)cancelAction;
- (void)showRecordingDisclaimer:(BOOL)isCloud expectedZRAValue:(NSNumber *)expectedZRAValue;
- (void)showAudioControlDisclaimer:(ZMUser *)user;
- (BOOL)isAudioControlDisclaimerShowing:(ZMUser *)user;
- (void)closeAudioControlDisclaimer:(ZMUser *)user;
- (void)closeAllAudioControlDisclaimer;
- (void)showAddToAudioControlGroupAlert:(ZMUser *)user;
- (BOOL)isAddToAudioControlGroupAlertShowing:(ZMUser *)user;
- (void)closeAddToAudioControlGroupAlert:(ZMUser *)user;
- (void)closeAllAddToAudioControlGroupAlert;
- (void)showRequestAudioControlAlert:(ZMUser *)user;
- (void)showRevokeCameraControllerAlertWithUserID:(ZMUserID)userID;
- (void)closeRevokeCameraControllerAlert;
- (void)showAddToCameraControlGroupAlert:(ZMUser *)user;
- (void)showAvatarApplyFailedAlert;
- (void)closeAvatarApplyFailedAlert;
- (void)showVideoModelDownloadingAlert;
- (void)closeVideoModelDownloadingAlert;
- (void)closeLipsyncFailToLoadAlert;
- (void)closeRecordingDisclaimer;
- (void)showInviteToBOAlert:(NSString *)infoString
                 sessionBID:(NSString *)sessionBID
                sessionName:(NSString *)sessionName
   needShowStopShareWording:(BOOL)needShowStopShareWording;
- (void)closeInviteToBOAlert;
- (void)closeAllAddToCameraControlGroupAlert;
- (void)showWhiteboardInitiatingNotAllowedAlert;
- (void)showWhiteboardBannedAlert;
- (void)showWhiteboardSessionEndAlert;
- (void)showLipysncFailToLoadAlert;
- (BOOL)isInviteToBOAlertVisible;
- (nullable NSString *)inviteToBOAlertSessionBID;
- (nullable NSString *)inviteToBOAlertInfomationText;
- (nullable NSString *)inviteToBOAlertSessionName;
- (void)closeRequestAudioControlAlert;

#pragma mark - Migrated non-core meeting alerts
- (void)closeSaveBORoomsAlert;
- (void)showPSProducerNoInterChannelAlert;
- (void)showQAConflictAlert;
- (void)showRecordingHostNotInMeetingAlert;
- (void)showMiniWindowCannotRecodingAlert;
- (void)closeMiniWindowCannotRecodingAlert;
- (void)showAudioVideoUnavailableAlert; //ZOOM-748835
- (void)closeAudioVideoUnavailableAlert;
- (void)showWebinarReactionsEnabledAlertConfirmBlock:(void (^)(void))confirmAction;
- (void)showUnableSaveBORoomsAlertWithCode:(uint32_t)code;
- (void)showAICCannotStartAlert:(NSString *)message;
- (void)closeAICCannotStartAlert;
- (void)showAccountUpgradedAlert:(BOOL)isHost;
- (void)showClaimHostAlertWithResult:(int)inResult;
- (void)showExpelAlertWithUser:(ZMUser*)user inScreen:(NSScreen*)inScreen;
- (void)showRenameAlertWithUser:(ZMUser *)theUser inScreen:(NSScreen*)inScreen;
- (void)closeRenameAlertIfNeed;//ZOOM-68095
- (void)showRequestRecordPrivilegeAlert;
- (void)showDiskOverWriteAlert;
- (void)showMuteAllAlert;
- (void)closeMuteAllAlert;
- (void)showMuteOnEntryAlert;//ZOOM-35357
- (void)showPollingConflictAlert;//[Zoom-32870]
- (void)showRemoteControlRequestSendAlertWithUser:(ZMUser *)inUser requestBlock:(void (^)(void))requestBlock;
- (void)closeRemoteControlRequestSendAlert;
- (void)showRemoteControlRequestDeclineAlertWithUser:(ZMUser *)inUser requestBlock:(void (^)(void))requestBlock;
- (void)closeRemoteControlRequestDeclineAlert;
- (void)showAudioRecordAlertForError:(int)inError isCMR:(BOOL)inbCMR;
- (void)closeAudioRecordAlert;
- (void)showMeetingLockedAlertWhenInvite;
- (void)showWebinarLockRoleChangeAlert:(BOOL)inPromote;
- (void)closeMeetingLockedAlert;
- (void)showClipsShareContinueAlertWithContent:(nullable NSString *)content continueBlock:(nullable dispatch_block_t)continueBlock;
- (void)closeClipsShareContinueAlert;
- (void)showClipsNormalAlertWithContent:(nullable NSString *)content;
- (void)closeClipsNormalAlert;
- (void)showRecordAudioUnavailableAlert;
- (void)showRecordVideoUnavailableAlert;
- (void)showRecordShareUnavailableAlert;
- (void)showNotSupportAnnotationUserJoinAlert;
- (void)showCMRVolumeFullAlertWithGracePeriod:(long long)gracePeriod
                                   editAccess:(BOOL)canEdit
                                  detailLink:(NSString *)detailLink
                              isOriginalHost:(BOOL)isOriginalHost
                         canStartLocalRecord:(BOOL)canStartLocalRecord;
- (void)showMulti2SingleShareAlert:(int)iParam;
- (void)closeMulti2SingleShareAlert;
- (void)closeFreeTrialExtendAlert;//ZOOM-15067
- (void)showFreeTrialExtendFailAlert:(int)errorCode;//ZOOM-15067
- (void)showAllowTempTalkErrorAlert:(int)userId baseWindow:(NSWindow*)baseWindow;//ZOOM-15291
- (void)closeAllowTempTalkErrorAlert;//ZOOM-15291
- (void)closeAllowTempTalkErrorAlertIfNeed;//ZOOM-15291
- (void)showStopCloudRecordingAlert;//[Zoom-25471]
- (void)closeStopCloudRecordingAlert;//[Zoom-25471]
- (void)hostKeyVerifiedWithResult:(int)inResult;
- (void)showSpotlightUnmutedAlert;
- (void)closeSpotlightUnmutedAlert;
- (void)showCloudRecordKMSFailedAlert;
- (void)hideCloudRecordKMSFailedAlert;
- (void)showDragFailAlert:(NSString *)errMsg;
- (void)showCloseAllBOAlertWithCountDown:(NSInteger)countDown;
- (void)closeCloseAllBOAlert;
- (void)showCloseBOAlertWithCountDown:(NSInteger)countDown havePBORoom:(BOOL)havePBORoom;
- (void)closeCloseBOAlert;
- (void)showClosePBOAlertWithCountDown:(NSInteger)countDown;
- (void)closeClosePBOAlert;
- (void)showSaveBORoomsAlert;
- (void)closeUnableSaveBORoomsAlert;
- (void)showLaunchNextBOSessionAlertWithSeconds:(NSInteger)seconds completionBlock:(dispatch_block_t)completionBlock;
- (void)closeLaunchNextBOSessionAlert;
- (BOOL)isLaunchNextBOSessionAlertVisible;
- (void)showPinUserWarningWhenSpotlighting:(ZMUser*)zmUser replace:(BOOL)replace;
- (void)showSpotlightWarningWhenPinnedUser:(ZMUser*)zmUser replace:(BOOL)replace;
- (void)showSpotlightWarningWhenPinnedUser:(ZMUser*)zmUser replace:(BOOL)replace actionBlock:(ZMSpotlightWarningBlock)actionBlock;
- (void)showRecordDisabledByInfoBarrierAlert;
- (void)closeRecordDisabledByInfoBarrierAlert;
- (void)showImmersiveStopAlert:(void(^)(void))block;
- (void)showStartFocusModeAlert:(void(^)(void))block;
- (void)showMoveAllUserToGreenRoomAlert:(NSUInteger)action;
- (void)showPromoteAlertWithUser:(ZMUser*)zmUser;
- (void)showAccessBackstageFailAlert;
- (void)showRenamedByHostAlert;
- (void)showCommonRecordingRequestAlertPanel:(NSString *)message info:(NSString *)infoText;
- (void)showRecordingManagePrivilegeAlert:(ZMRecordPermissionReq *)req;
- (void)showPermissionNeedAlert;
- (BOOL)isRecordingManagePrivilegeAlertShowing;
- (BOOL)isPermissionNeedAlertShowing;
- (void)closeCommonRecordingRequestAlertPanel;
- (void)closeRecordingManagePrivilegeAlert;
- (void)closePermissionNeedAlert;
- (void)showStartProctoringModeAlert:(void (^)(BOOL hostOnly))confirmAction;
- (void)closeStartProctoringModeAlert;
- (void)showProctoringModeBecomeCoHostAlert;
- (void)closeProctoringModeBecomeCoHostAlert;
- (void)showRemoteForbiddedAlert;
- (void)closeRemoteForbiddedAlert;
- (void)closeWebinarReactionsEnabledAlert;
- (void)showCantChangeThemeAlert;
- (void)showStopAicAfterStopRecordingAlert;
- (void)closeStopAicAfterStopRecordingAlert;
- (void)showDepromoteAlertWithError:(NSInteger)errorCode;
- (void)closeExpelAlert;
- (void)closeExpelAlertIfNeeded;
- (void)closeRenameAlert;
- (void)closeCantChangeThemeAlert;
- (void)closeCMRFullAlert;
- (void)closeDragFailAlert;
- (void)closePinUserWarningAlert;
- (void)closeImmerseAlert;
- (void)closeStartFocusModeAlert;
- (void)closeMoveAllUserToGreenRoomAlert;
- (void)closeRecordingHostNotInMeetingAlert;
- (void)closePromoteAlert;
- (void)closeAccessBackstageFailAlert;
- (void)closePSProducerNoInterAlert;
- (void)closeDepromoteAlert;

#pragma mark - Wired iOS sharing
- (void)showWirediOSShareSyncAlert:(NSString *)name;
- (void)closeWirediOSShareSyncAlert;

#pragma mark - Remote control
- (void)showRemoteControlRequestReceiveAlertWithUser:(ZMUser *)inUser
                                        approveBlock:(void(^)(void))approveBlock
                                        declineBlock:(void(^)(void))declineBlock;
- (void)closeRemoteControlRequestReceiveAlert;
- (BOOL)isRemoteControlRequestReceiveAlertShowing;

#pragma mark - Closed caption editor
- (void)showChangeCCEditorAlertWithNewUser:(ZMUser *)theUser
                             newEditorName:(nullable NSString *)newEditorName
                             oldEditorName:(nullable NSString *)oldEditorName;
- (void)closeChangeCCEditorAlert;

#pragma mark - Remote support
- (void)showRequestControlAlertWithUser:(ZMUser *)inUser type:(int)inType;
- (void)closeRequestControlAlert;

#pragma mark - Live streaming disclaimers
- (void)showRemindMeetingIsLivestreamedAlert;
- (void)closeRemindMeetingIsLivestreamedAlert;
- (void)showRemindMeetingKVSIsLivestreamedDisclaimer:(NSString *)title content:(NSString *)content;
- (void)closeRemindMeetingKVSIsLiveDisclaimer;

#pragma mark - Bandwidth limit
- (void)showBandWidthLimitAlert;
- (void)closeBandWidthLimitAlert;

#pragma mark - Suspend meeting
- (void)showSuspendAlert;//ZOOM-200525
- (void)closeSuspendAlertIfNeed;

#pragma mark - DLP
- (void)showDlpBlockAlert:(NSString *)policyName;//policyName is useless
- (void)showDlpCheckAlertWithConfirm:(void(^)(void))actionConfirm;
- (void)showQADlpCheckAlertWithConfirm:(void(^)(void))actionConfirm;
- (void)showQADlpBlockAlert;
- (void)closeDLPQACheckAlert;
- (void)closeDLPQABlockAlert;
- (void)closeDLPAlert;
- (void)closeDLPCheckAlert;

#pragma mark - Camera control
- (void)showRequestCameraControlAlertWithUserID:(ZMUserID)userID;
- (void)closeRequestCameraControlAlert;
- (void)showGiveCameraControlAlert:(ZMUser *)user;
- (void)closeGiveCameraControlAlert:(ZMUser *)user;
- (void)closeAllGiveCameraControlAlert;
- (BOOL)isGiveCameraControlAlertShowing:(ZMUser *)user;

#pragma mark - Whiteboard failures
- (void)showWhiteboardFailedAlert:(int)errCode cancelAction:(void(^)(void))cancelAction retryAction:(void(^)(void))retryAction;
- (void)closeWhiteboardFailedAlert;

#pragma mark - Simulive
- (BOOL)showSimuliveAlertIfNeed;
- (void)closeSimuliveAlert;

#pragma mark - Chat downloads
- (void)showChatDownloadFileAlert:(id<IZMMTChatMessageModel>)message showCheckBox:(BOOL)showCheckBox action:(void(^)(BOOL))action;
- (void)closeChatDownloadFileAlert;

#pragma mark - Live transcript responses
- (void)showDeclineLiveTranscriptRequestAlert;
- (void)closeDeclineLiveTranscriptRequestAlert;
- (void)showLiveTranscriptResponseAlertWithFromUser:(ZMUser *)fromUser bAnonymous:(BOOL)bAnonymous;
- (void)closeLiveTranscriptResponseAlert;
- (BOOL)isLiveTranscriptResponseAlertShowing;

#pragma mark - Chat DLP and meeting channels
- (void)showChatDeletedByDlpAlert;
- (void)closeChatDeletedByDlpAlert;
- (void)showAddToMeetingChannelAlert:(NSString*)content moreUrl:(nullable NSString *)moreUrl actionBlock:(void (^)(BOOL))actionBlock;
- (void)closeAddToMeetingChannelAlert;
- (BOOL)isRequestLiveStreamAlertShowing;

#pragma mark - Live streaming requests
- (void)showRequestLiveStreamAlert:(NSString*)userName reqURL:(NSString*)reqURL reqName:(NSString*)reqName;
- (void)closeRequestLiveStreamAlert;

#pragma mark - Production Studio
/// Show start share confirmation alert
/// @param confirmBlock Confirmation callback
- (void)showPSStartShareAlert:(void(^)(void))confirmBlock;
- (void)closePSStartShareAlert;
/// Show go to main stage confirmation alert
/// @param isShare Whether to include share
/// @param confirmBlock Confirmation callback
- (void)showPSGoMainStageAlertWithShare:(BOOL)isShare confirmBlock:(void(^)(void))confirmBlock;
- (void)closePSGoMainStageAlert;
/// Show open PS window confirmation alert
/// @param confirmBlock Confirmation callback
- (void)showPSOpenWindowAlertConfirmBlock:(void(^)(void))confirmBlock;
- (void)closePSOpenWindowAlert;
/// Show PS ready opened alert
- (void)showPSReadyOpenedAlert;
- (void)closePSReadyOpenedAlert;
/// Show join breakout session confirmation alert (will stop live streaming)
/// @param confirmBlock Confirmation callback
- (void)showPSJoinWBOAlertConfirmBlock:(void(^)(void))confirmBlock;
- (void)closePSJoinWBOAlert;

#pragma mark - Companion streaming
- (void)showZECompanionHostReqStreamOnAlertConfirmBlock:(void (^)(void))confirmAction cancelBlock:(void (^)(void))cancelAction;
- (BOOL)isZECompanionHostReqStreamOnAlertShowing;
- (void)closeZECompanionHostReqStreamOnAlert;

#pragma mark - AI interpretation voice disclaimer
- (void)showAIInterpretationSimulateVoiceDisclaimerByUser;
- (void)showAIInterpretationSimulateVoiceDisclaimer;
- (void)closeAIInterpretationSimulateVoiceDisclaimer;

// Closed caption / live transcript alerts
- (void)showLiveTranscriptRequestAlert;
- (void)closeLiveTranscriptRequestAlert;
@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTAlertMgr_h */

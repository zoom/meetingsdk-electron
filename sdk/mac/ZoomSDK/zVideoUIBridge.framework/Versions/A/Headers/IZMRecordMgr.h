//
//  IZMRecordMgr.h
//  VideoUIBridge
//
//  Created by geno.chen on 2022/11/13.
//

#ifndef IZMRecordMgr_h
#define IZMRecordMgr_h

#define kRecordingResourceInvalidIndex  SSB_MC_IMMERSIVE_RECODING_RESOURCE_INDEX_BASE+999

@class ZMUser, ZMConfSession;
@class ZMRecordPermissionReq, ZMToolBarComponent, ZMTopbarBaseItem, ZMButton, ZMMenuItem;
@protocol ZMToolBarComponentDelegate, ZMMenuItemProtocol;

/**
 * @router ZMMTShared
 */
@protocol IZMRecordMgr <ZMRoutableObject>

- (void)onRecord;
- (void)setRecordContent:(BOOL)inbStart;
- (void)stopRecording:(BOOL)shouldStopCMR needStopAic:(BOOL)needStopAic;
- (void)allowLocalRecordPermission:(ZMRecordPermissionReq *)req isPersistent:(BOOL)isPersistent;
- (void)denyLocalRecordPermission:(ZMRecordPermissionReq *)req isPersistent:(BOOL)isPersistent;
- (BOOL)canShowLocalRecordInterface;
- (BOOL)canShowCMRRecordInterface;
- (void)showStopCloudRecordingAlert;
- (void)onCMRRecordWithExpectedZRAValue:(NSNumber *)expectedZRAValue;
- (void)onCMRRecordWithExpectedZRAValue:(NSNumber *)expectedZRAValue needStopAic:(BOOL)needStopAic;

- (void)onConfReady;
- (void)cleanUp;
- (void)updateRecordUI;
- (void)updateRecordOperationUI;
- (void)onCMRRecord;
- (void)onPauseResumeRecord;
- (void)setScreenResolution:(NSSize)screenSize;
- (void)showRemindMeetingIsRecordingAlertIfNeeded;
- (BOOL)permissionForAudioLog;
- (void)onRecordingSalesAnalyticsStatusChanged:(ZMConfSession *)session;
- (void)onReceiveLocalRecordPermission:(NSString *)reqId user:(ZMUser *)sender;
- (void)onReceiveLocalRecordPermissionRsq:(BOOL)isTimeOut isPermission:(BOOL)isPermission;
- (void)userAvatarChangedWithUser:(ZMUser *)user;
- (void)resetRecordNameCache;
@property (nonatomic, assign) BOOL isStartingRecordingWithZRA;
#ifdef __cplusplus
- (void)notifyGetUserRecordPic:(SSB_MC_RECORDER_USER_VIDEO_GET_PIC_INFO)type zmUser:(ZMUser *)user;
#endif

@optional
@property (nonatomic, assign) BOOL isLocalRecordRequestPending;
@property (nonatomic, assign) BOOL isRecordAudioErrDlgOpenedBefore;
- (void)cancelTrackingAudioStatusForRecord;

- (void)updateBacksplashIfNeeds:(BOOL)isStart;
- (void)setNeedUpdateRecordContent:(BOOL)needUpdate;

- (void)confirmToStartCMR;
- (void)confirmToStartCMRWithExpectedZRAValue:(NSNumber *)expectedZRAValue;
- (void)confirmToStartLocalRecord;
- (void)checkDocsAndWhiteboardCapture;

//MARK: Smart Recording

- (void)startCMRWithAICompanion;
- (void)onCMRSettingOptionChanged;
- (void)requestCMR;
- (void)requestLocalRecord;
- (void)requestEnableSmartRecording;
- (void)onRequestCMREnableStatusChanged;
- (void)onSmartRecordingStatusChanged;
- (void)startCMRWithAICompanion:(NSString *)reqID sender:(ZMUserID)senderId;
- (void)closeRecordingAlertIfNeed;

//callback
- (void)onStartCMRRequestReceived:(NSString *)reqID sender:(ZMUserID)senderId;
- (void)onStartCMRRequestResponseReceived:(BOOL)bTimeOut decline:(BOOL)bDecline;
- (void)onEnableSmartRecordingResult:(BOOL)succ error:(long long)error_code;

//ZOOM-773690
- (void)onCMRControlFlagChanged:(ZMUser *)user;
// ZOOM-1348464: Host/cohost presence or authorized-feature roster bits changed
- (void)onAuthorizedFeatureControlChanged:(ZMUser *)user;

- (void)userVideoStatusChangedNotification:(ZMUser *)zmUser;

@end


/**
 * @router ZMMTShared
 */
@protocol IZMMTRecordingStatusPresenter <ZMRoutableObject>
- (void)showRemindMeetingIsRecordingAlertIfNeeded;
@property (nonatomic, readonly) BOOL isTopbarRecordingItemShown;
- (void)updateRecordUI;
@end

@protocol IZMRecordToolbarComponent <NSObject>
- (void)showErrorBadge;
@end

@protocol IZMRecordingFitMenuProvider <NSObject>
@property (nonatomic, weak) id<ZMToolBarComponentDelegate> delegate;
@property (nonatomic, copy) NSString *identifier;
- (NSMutableArray<id<ZMMenuItemProtocol>> *)generateMenuItems;
- (ZMMenuItem *)generateMenuItemUsedForMoreMenu;
- (void)updateUI;
- (BOOL)closeOptionMenu;
@end

@protocol IZMRecordingTopbarItem <NSObject>
@property (nonatomic, readonly) ZMButton *recordingButton;
- (NSString *)recordingStatusText;
- (BOOL)isMouseOverButton;
@end

@protocol IZMRecordingTopbarControls <ZMRoutableObject>
@property (nonatomic, weak) ZMTopbarBaseItem<IZMRecordingTopbarItem> *item;
@property (nonatomic, readonly) BOOL isMenuShowing;
- (void)update;
- (void)showRecordingMenu;
- (void)hideRecordingMenu;
- (BOOL)isMouseOverMenu;
- (void)meetingAppearanceDidChange;
- (void)cleanUp;
@end

#endif /* IZMRecordMgr_h */

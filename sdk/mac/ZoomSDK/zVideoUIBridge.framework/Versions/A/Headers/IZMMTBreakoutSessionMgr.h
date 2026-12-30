//
//  IZMMTBreakoutSessionMgr.h
//  VideoUI
//
//  Created by Howie Xu on 12/13/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#ifndef IZMMTBreakoutSessionMgr_h
#define IZMMTBreakoutSessionMgr_h

typedef NS_ENUM(NSInteger, ZMBOBroadcastVoiceStatus) {
    ZMBOBroadcastVoiceStatusStop = 0,
    ZMBOBroadcastVoiceStatusStart,
};

//////////////////////////////////////////////
//external should keep the same as othe define
/////////////////////////////////////////////
//CmmConfApi.h
//enum BO_CONTROL_STATUS
//{
//    BO_CONTROL_STATUS_EDIT        = 1,    //edit & assign
//    BO_CONTROL_STATUS_STARTED    = 2,    //click start, in BO
//    BO_CONTROL_STATUS_STOPPING    = 3,    //click stop, waiting for stopping BO
//    BO_CONTROL_STATUS_ENDED        = 4        //ended
//};
enum
{
    ZMBO_STATUS_EDIT        = 1,    //edit & assign
    ZMBO_STATUS_STARTED    = 2,    //click start, in BO
    ZMBO_STATUS_STOPPING    = 3,    //click stop, waiting for stopping BO
    ZMBO_STATUS_ENDED        = 4,    //ended
    ZMBO_STATUS_UNSIGNED,         //for unsigned attendee after started BO
};

//enum BO_HELP_REQUEST_RESULT
//{
//    BO_HELP_REQUEST_RESULT_ACCEPT,    //host receive the help request and there is no other one currently requesting for help
//    BO_HELP_REQUEST_RESULT_BUSY,    //host is handling other's request with the request dialog, no chance to show dialog for this request
//    BO_HELP_REQUEST_RESULT_IGNORE,    //host click "later" button or close the request dialog directly
//    BO_HELP_REQUEST_RESULT_NO_SEND    //host already in your BO meeting
//};

enum
{
    HELP_REQUEST_RESULT_ACCEPT,    //host receive the help request and there is no other one currently requesting for help
    HELP_REQUEST_RESULT_BUSY,    //host is handling other's request with the request dialog, no chance to show dialog for this request
    HELP_REQUEST_RESULT_IGNORE,    //host click "later" button or close the request dialog directly
    HELP_REQUEST_RESULT_NO_SEND    //host already in your BO meeting
};


//enum BO_USER_ACTION_TYPE
//{
//    BO_USER_ACTION_TYPE_JOIN_BO,                //Join BO, leave from master conference
//    BO_USER_ACTION_TYPE_BACK_CONF,                //Leave BO, back to master conference
//    BO_USER_ACTION_TYPE_LEAVE_CONF,                //Leave conference
//    BO_USER_ACTION_TYPE_SWITCH_BO                //Leave this BO, switch from one BO to another (host can do it)
//};


enum
{
    USER_ACTION_TYPE_JOIN_BO,                //Join BO, leave from master conference
    USER_ACTION_TYPE_BACK_CONF,                //Leave BO, back to master conference
    USER_ACTION_TYPE_LEAVE_CONF,                //Leave conference
    USER_ACTION_TYPE_SWITCH_BO,                //Leave this BO, switch from one BO to another (host can do it)
    USER_ACTION_TYPE_NONE,
};



//enum BO_USER_STATUS
//{
//    BO_USER_STATUS_IN_MASTER = 1,        //in master conference
//    BO_USER_STATUS_IN_BO = 2,          //in BO
//    BO_USER_STATUS_LEAVE = 3           //leave meeting, leave BO and back to master conference, will leave then join
//};

enum
{
    USER_STATUS_IN_MASTER = 1,        //in master conference
    USER_STATUS_IN_BO = 2,          //in BO
    USER_STATUS_LEAVE = 3,           //leave meeting, leave BO and back to master conference, will leave then join
    USER_STATUS_SESSION_ENDING,
};

//enum BO_USER_TYPE
//{
//    BO_USER_TYPE_SCHEDULED = 1,            //scheduled by host
//    BO_USER_TYPE_OTHER = 2              //join BO without expect, for example: host join BO
//};

enum
{
    USER_TYPE_SCHEDULED = 1,            //scheduled by host
    USER_TYPE_OTHER = 2              //join BO without expect, for example: host join BO
};

typedef NS_ENUM(NSUInteger, ZMBOType) {
    ZMBOTypeDefault = 0,
    ZMBOTypeNextBO,
};

@class ZMBOPollInfoModel;
@class ZMNextBODataMgr;

@protocol IZMBOSessionDataItem <NSObject>

@property (nonatomic, strong) NSString *sessionName;
@property (nonatomic, strong) NSString *sessionBID;
@property (nonatomic, assign, readonly) NSInteger attendeeCount;

@end

@protocol IZMLegacyBOAlertPanel;

/// External callers use this always-resident service; UI loading is an implementation detail.
/// Use ZMLegacyBOHelper directly for stateless legacy BO queries.
/** @router ZMMTShared */
@protocol IZMMTBreakoutSessionMgr <ZMRoutableObject, ZMMTForceUpdateProtocol>
- (BOOL)shouldRedirectBOButton;
- (NSInteger)boStoppingSeconds;
- (void)cancelTickPerform;
@property (nonatomic, assign, readonly) BOOL isBoConfReady;
- (void)joinBO:(NSString *)sessionBID :(NSString *)sessionName;
- (void)leaveBO;
- (void)closeBroadVoiceIfNeeded;
@property (nonatomic, assign, readonly) BOOL isBOHostAvailable;
@property (nonatomic, assign, readonly) BOOL isMyBroadcastSpeaking;
- (void)syncBOOverlayFrameToCurrentWindowIfNeeded;
- (void)cleanUp;
- (void)onCoHostStatusChanged:(ZMUserID)userID;
- (void)startBroadcastSpeakingByShortcut;
- (void)stopBroadcastSpeakingByShortcut;
- (BOOL)broadcastSpeakingToBo:(BOOL)start;
- (void)onStartStopBroadcastVoice;
- (BOOL)isBroadcastSpeaking;
- (NSString *)broadcastSpeakingNoticeString;
- (ZMBOBroadcastVoiceStatus)mainDlybroadcastVoiceStatus;
- (void)onSpeechToBOStatusChanged:(BOOL)start;

// UI requests are skipped when the optional UI service is unavailable.
- (void)saveBreakoutGroupWithName:(NSString *)groupName attachMeetingID:(BOOL)attach;
- (void)stopBOSessions;
- (void)stopPBOSessions;
- (void)stopAllBOSessions;
- (id)newPollRoomInfoWithName:(NSString *)name userList:(NSArray<NSString *> *)userList;
- (void)showBOWindowFromPoll:(NSArray<ZMBOPollInfoModel *> *)pollInfoArray;
- (void)refreshBOUIAfterFeatureReady;
- (void)onPBOAttendeeMovedWithUniqueJoinIndex:(ZMUserID)uniqueJoinIndex
                                       roomID:(NSString *)roomID
                             isUserUnassigned:(BOOL)isUserUnassigned;
- (NSArray<id<IZMBOSessionDataItem>> *)getMovoToRoomsWithUniqueJoinIndex:(ZMUserID)uniqueJoinIndex;
- (BOOL)isUnassignedUserWithUniqueJoinIndex:(ZMUserID)uniqueJoinIndex;
- (BOOL)canGetAttendeeByUniqueJoinIndex:(ZMUserID)uniqueJoinIndex;
- (void)hideAllDlg;
- (BOOL)shouldShowBOUnassignedTip;
- (BOOL)isBOButtonVisible;
- (void)onBOButtonClicked:(id)sender;
- (void)onBOModeratorChanged;
- (void)updateAllButtons;
- (BOOL)coHostCanControlBOAndChangeBOBySelf;
- (BOOL)areBODialogsVisible;
- (void)saveBreakoutRoomsStatusChangeWithCode:(uint32_t)code;
- (ZMAlertPanel<IZMLegacyBOAlertPanel> *)newInviteAlert;
@property (nonatomic, assign, readonly) int unsignedAttendeeCount;
- (int)boStatus;
@end

@protocol IZMMTBreakoutSessionProtocol <NSObject>

@optional
- (void)onReachParticipantLimits:(BOOL)reach isNextBO:(BOOL)isNextBO;
- (void)onBOCanReturnMainChanged;

@end


@protocol IZMLegacyBOAlertPanel <NSObject>
@property (nonatomic, copy) NSString *sessionBID;
@property (nonatomic, copy) NSString *sessionName;
@property (nonatomic, strong) ZMTextField *textField;
@property (nonatomic, strong) ZMCheckButton *attachCheckButton;
- (void)addBOAccessoryView;
- (void)setRoomNameMaxLength:(NSInteger)maxLength;
- (void)cleanUp;
@end
@protocol IZMLegacyBOToolbarTips <NSObject>
- (BOOL)isBOTipShowing;
- (void)showBOTipWithTipString:(NSString *)tipString;
- (void)hideBOTip;
- (void)showBOUnsignUserTipWithTipString:(NSString *)tipString;
- (void)hideBOUnsignUserTip;
@end

/** @router ZMMTShared */
/// Internal UI service used by the runtime and Legacy BO views.
/// Other features should call IZMMTBreakoutSessionMgr.
@protocol IZMLegacyBOUIMgr <ZMRoutableObject, ZMMTForceUpdateProtocol>
- (void)onCoHostStatusChanged:(ZMUserID)userID;
- (void)onSpeechToBOStatusChanged:(BOOL)start;
- (void)saveBreakoutGroupWithName:(NSString *)groupName attachMeetingID:(BOOL)attach;
- (void)stopBOSessions;
- (void)stopPBOSessions;
- (void)stopAllBOSessions;
- (id)newPollRoomInfoWithName:(NSString *)name userList:(NSArray<NSString *> *)userList;
- (void)showBOWindowFromPoll:(NSArray<ZMBOPollInfoModel *> *)pollInfoArray;
- (void)onPBOPermissionChanged:(NSInteger)oldPermission newPermission:(NSInteger)newPermission;
- (void)onPBORoomAdd:(NSInteger)roomCount;
- (void)updateCreateSessionDlg;
- (BOOL)isPBOUILoaded;
- (BOOL)isPBOReady;
- (void)refreshBOUIAfterFeatureReady;
- (void)onPBOAttendeeMovedWithUniqueJoinIndex:(ZMUserID)uniqueJoinIndex
                                       roomID:(NSString *)roomID
                             isUserUnassigned:(BOOL)isUserUnassigned;
- (NSArray<id<IZMBOSessionDataItem>> *)getMovoToRoomsWithUniqueJoinIndex:(ZMUserID)uniqueJoinIndex;
- (BOOL)isUnassignedUserWithUniqueJoinIndex:(ZMUserID)uniqueJoinIndex;
- (BOOL)canGetAttendeeByUniqueJoinIndex:(ZMUserID)uniqueJoinIndex;
@property (nonatomic, assign) int unsignedAttendeeCount;
@property (nonatomic, assign) BOOL startBOBySelfTagForTollBar;
@property (nonatomic, assign) BOOL stopBOBySelfTagForTollBar;
@property (nonatomic, assign) BOOL shouldNotPopupBOPanel;
@property (nonatomic, assign) BOOL isMyselfOperationFromZapp;
- (void)showWindow:(BOOL)show;
- (void)hideAllDlg;
- (void)hideDialogsForJoiningBO;
- (void)hideDialogsForLeavingBO;
@property (nonatomic, assign) BOOL remainSecondsTimerStartedBefore;
- (void)updateStoppingCountdownUI:(int)seconds;
- (void)showBOStopRequestUI:(int)seconds inBOMeeting:(BOOL)inBOMeeting coHostCanControlBO:(BOOL)isCoHostCanControlBO;
- (BOOL)shouldShowBOUnassignedTip;
- (BOOL)shouldShowBOChooseAskMenu;
- (BOOL)isBOButtonVisible;
- (void)onBOButtonClicked:(id)sender;
- (void)onBOModeratorChanged;
- (void)closeBOSessionDirect:(BOOL)isDirect;
- (NSString*)createSession:(NSString*)name;
- (void)deleteSession:(NSString*)BID;
- (void)deleteAllSession;
- (void)updateSessionInfo:(NSString*)BID sessionName:(NSString*)name userArray:(NSArray*)array;
- (void)UpdateUnassignedUserToThisBO:(NSString*)BID userGUID:(NSString*)user;
- (void)SwitchAssignedUserToThisBO:(NSString*)BID userGUID:(NSString*)user;
- (void)moveBOUserToMainSeesion:(NSString *)masterConfUserGUID removeFromBOList:(BOOL)removeFromBOList force:(BOOL)force;
- (BOOL)updateBOConfigWhileBOInAction;
- (BOOL)sendWantChangeBOConfigWhileBOInAction;
- (void)sendWantLeaveBORequest:(NSString *)userGUID removeFromBOList:(BOOL)removeFromBOList force:(BOOL)force;
- (void)SendAssignBORequest:(NSString *)userGUID BID:(NSString *)BID;
- (void)startSessions;
- (void)stopSessions:(BOOL)allSessions;
- (NSString*)getSessionName;
- (void)notifyHelpRequestHandled:(int)result;
- (void)RequestForHelp;
- (BOOL)IsBOControllerInThisBOMeeting;
- (void)broadcastMessage:(NSString*)message;
- (void)updateAllButtons;
- (BOOL)isWebPreAssignEnabled;
- (BOOL)isWebPreAssignWaitingForDownload;
- (BOOL)getWebPreBOList:(NSMutableDictionary*)dict sessions:(NSMutableArray*)sessionArray;
- (void)setPreAssign:(BOOL)choosePreassign;
- (BOOL)isPreAssignEnabled;
- (void)showAskForHelp;
- (void)reloadBOListData;
- (int)boStatus;
- (BOOL)coHostCanControlBOAndChangeBOBySelf;
- (BOOL)areBODialogsVisible;
- (void)setBOConfigData;
- (void)updateBOConfigData:(BOOL)updateSelfChooseOption;
- (BOOL)canShowAddRoomButtonWhileStart;
- (void)tryCreateByIndexWhenBOStarted:(NSString *)name;
- (BOOL)canDeleteWhileStart:(NSString *)BID;
- (void)tryDeleteWhenBOStarted:(NSString *)BID;
- (BOOL)canRenameWhileStart:(NSString *)BID;
- (void)tryRenameWhenBOStarted:(NSString *)BID newName:(NSString *)name;
- (void)updateCreateBOUI;
- (void)clearCreateBOFromPollData;
- (void)closeAlerts;
- (void)saveBreakoutRoomsStatusChangeWithCode:(uint32_t)code;
- (void)updateSessionExpandDic;
- (void)updateAudioFlashTimer:(BOOL)forcedEnd;
- (BOOL)isMainDlgVisible;
- (NSInteger)getMainDlgAssignButtonMinwidth;
- (NSImage *)getMainDlgBODefaultAvatar;
- (NSImage *)getMainDlgBODefaultAvata2;
- (BOOL)startBroadcastVoiceByBOPanel;
- (BOOL)shouldShowPBORoom;
- (void)onNextBOInfoSyncCompleted:(BOOL)success;
- (void)stopCurrentBOSessionsForNextBO;

/// Called by the runtime only after it has rebound the legacy C++ sink.
- (void)onOldBOMgrReset;
- (void)onReachParticipantLimits:(BOOL)reach isNextBO:(BOOL)isNextBO;
- (void)refreshAfterLoading;
- (ZMAlertPanel<IZMLegacyBOAlertPanel> *)newInviteAlert;

@optional
#ifdef __cplusplus
- (void)OnBORunTimeElapsed:(CmmUInt32) nElapsed Schedule:(CmmUInt32) nScheduleTime;
- (void)OnConfigDataChanged:(const CmmBOConfigData&) oldData ConfigData:(const CmmBOConfigData&) newData;
- (void)OnBOActivityChanged:(const CString&)strUserGUID userBOActivity:(const UserBOActivity&) aActivity;
- (void)OnBOConfReady;
- (void)OnBOUserListUpdated:(const CmmUdpateBOObjectList&) updatedBOList updateBOSessionData:(BOOL)update;
- (void)OnMasterConfHostChanged:(const CString&)strHostGUID IsHost:(BOOL)ishost;
- (void)OnMasterConfUserListUpdated:(const std::vector<CmmUserChangeStatus>&)data;
- (void)OnBOStartRequestReceived:(ICmmBOObjectPtr)boObject nodeID:(CmmUInt32)sourceMasterConfNodeID;
- (void)OnHelpRequestReceived:(const CString&)strUserGUID;
- (void)OnBOControlStatusChanged:(int)status;
- (void)OnHelpRequestHandleResultReceived:(int)result;
- (void)OnBOControllerJoinedThisBOMeeting:(int)isJoin;
- (void)OnNewBroadcastMessageReceived:(const CString&)strMsg sender:(CMM_USERID)sendId;
- (void)OnBOSwitchRequestReceived:(ICmmBOObjectPtr)pNewBOObject nodeID:(CmmUInt32)sourceMasterConfNodeID;
- (void)OnReturnToMainSession:(CmmUInt32)sourceMasterConfNodeID;
- (void)OnBORChangedWhenStarted:(NSMutableArray *)BIDArray;
- (void)OnBOTitleChangedWhenStarted:(NSMutableArray *)BIDArray;
- (void)OnZappOperateBo:(BoOperationInfo)operationInfo;
- (void)OnTryChangingBOControlStatusTimeout:(int)status;
#endif
@end

#endif /* IZMMTBreakoutSessionMgr_h */

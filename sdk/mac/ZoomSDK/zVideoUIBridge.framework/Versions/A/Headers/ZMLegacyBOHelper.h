#import <Foundation/Foundation.h>

/// Stateless legacy BO queries shared by VideoUI and BreakoutRoomUI.
/// Reads current Common/session objects; never owns a sink or creates BO UI.
@interface ZMLegacyBOHelper : NSObject
+ (BOOL)canLeaveBOandReturnToMain;
+ (BOOL)shouldShowBORemainTimer;
+ (uint32_t)getBORemainTime;
+ (BOOL)isBOHost;
+ (BOOL)isBOModerator;
+ (BOOL)isInBo:(int)userID;
+ (BOOL)isBOEnable;
+ (BOOL)isBOSession;
+ (NSString*)getMeetingName;
+ (BOOL)isBOControllerInMasterConf;
+ (BOOL)isMasterConfHost;
+ (BOOL)IsDisplayAsHost:(int) nUserID;
+ (BOOL)IsDisplayAsCoHost:(int) nUserID;
+ (BOOL)IsSupportForceJoinAndLeaveBO:(NSString *)userGUID;
+ (BOOL)IsBOHostSupportForceJoinAndLeaveBO;
+ (BOOL)IsAssignedBOUserSupportSwitch:(NSString*) userGUID;
+ (BOOL)amIAssignedToBO;
+ (BOOL)isBOInStopping;
+ (BOOL)isAttendeeCanJoinBySelf;
+ (BOOL)needWaitingSecondsWhenStopBO;
+ (BOOL)canOpenControllerPanel;
+ (BOOL)isAllowChangeBOConfigWhileBOInActionEnabled;
+ (BOOL)isSupportChangeBOConfigWhileBOInAction;
+ (BOOL)canOpenSelfChooseRoomPanel;
+ (BOOL)canShowMoveToMainSession:(NSString*)BID userGUID:(NSString*)user;
+ (NSString*)getSelfSessionBID;
+ (BOOL)needPromptStopShareWhenSwitchRoom;
+ (void)setNeedPromptStopShareWhenSwitchRoom:(BOOL)needPrompt;
+ (BOOL)canEditBO;
+ (NSInteger)maxBORoomCount;
+ (BOOL)isDefaultConfigEnabled;
+ (BOOL)isBroadcastMsgEnabled;
+ (BOOL)isBroadcastVoiceMsgEnabled;
+ (BOOL)isAutoMoveToMainSessionAvailable;
+ (NSString *)getGUIDWithUserID:(uint32_t)userID;
+ (BOOL)haveBroadcastVoiceCapacity;
+ (BOOL)isConnectedAudio;
+ (BOOL)isConnectedAudioAndUnmute;
@end

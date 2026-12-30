//
//  IZMMTClipsShareMgr.h
//  VideoUIBridge
//
//  Created by Michael Lin on 2024/11/18.
//

#ifndef IZMMTClipsShareMgr_h
#define IZMMTClipsShareMgr_h

typedef NS_ENUM(NSUInteger, ZMClipsShareStatus) {
    ZMClipsShareStatusIdle = 0,
    ZMClipsShareStatusStarting,
    ZMClipsShareStatusPlaying,
    ZMClipsShareStatusPaused,
};
@class ZMMTClipsSharePropertyModel, ZMMTClipsShareContentStatus;

/**
 * @router ZMMTShared
 */
@protocol IZMMTClipsShareMgr <ZMRoutableObject>

- (BOOL)isFilePickerShown;
- (BOOL)isClipsSharingAllowed;
- (BOOL)isOptimizeVideoShare;
- (nullable NSNumber *)isShareWatermarkEnabled;
- (BOOL)isClipsSettingEnable;
- (void)stopClipsShare;
- (void)showFilePickerWindowWithOptimizeVideoShare:(BOOL)optimizeVideoShare enableWatermark:(BOOL)enableWatermark;
- (void)closeFilePickerWindow;
- (void)showClipsShareSetting;
- (BOOL)isShareClipLinkInChatEnabled;
- (void)setShareClipLinkInChatEnabled:(BOOL)enabled;

- (nullable ZMMTClipsSharePropertyModel *)mySharePropertyModel;
- (void)resetMyPropertyModel;
- (nonnull ZMMTClipsSharePropertyModel *)sharePropertyModelForOwnerID:(ZMUserID)ownerID;
- (void)resetSharePropertyModelForOwnerID:(ZMUserID)ownerID;

- (void)startShareClips:(nullable NSDictionary *)params;
- (void)onClipsStartShareRequestFailed:(BOOL)isTimeOut;
- (void)onClipsInviteGatewayFailedWithErrorCode:(int64_t)errorCode;
- (void)onClipsShareStateMessageUpdatedWithGatewayID:(ZMUserID)gatewayID code:(NSInteger)code message:(nullable NSString *)message session:(nullable ZMConfSession *)session;
- (void)onClipsShareStartedWithIsMyClips:(BOOL)isMyClips shareSourceID:(uint32_t)shareSourceID session:(nullable ZMConfSession *)session;
- (void)onClipsShareStoppedWithIsMyClips:(BOOL)isMyClips shareSourceID:(uint32_t)shareSourceID session:(nullable ZMConfSession *)session;
- (void)onClipsShareContentStatusUpdated:(nonnull ZMMTClipsShareContentStatus *)status shareSourceID:(uint32_t)shareSourceID session:(nullable ZMConfSession *)session;
@end

/**
 * @router ZMMTShared
 * Resident host operations required by the optional Clips manager.
 */
@protocol IZMMTClipsShareHost <ZMRoutableObject>

- (ZMUserID)getRealUserID:(ZMUserID)userID;
- (BOOL)canShowShareClipsBtn;
- (BOOL)canShowShareClipsSetting;
- (BOOL)shouldStopShareClips;
- (BOOL)checkCanStartShareClipsAndContinue:(nullable dispatch_block_t)continueBlock;
- (BOOL)isHostAllowParticipantShareClips;
- (BOOL)isDirectShareClient;
- (void)refreshShareSelectAdvancedTabData;
- (BOOL)isShareClipLinkInChatEnabled;
- (void)setShareClipLinkInChatEnabled:(BOOL)enabled;

@end

#endif /* IZMMTClipsShareMgr_h */

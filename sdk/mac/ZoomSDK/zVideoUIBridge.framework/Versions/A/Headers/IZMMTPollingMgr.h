//
//  IZMMTPollingMgr.h
//  VideoUIBridge
//
//  Created by Carol.Li on 2024/3/26.
//

#ifndef IZMMTPollingMgr_h
#define IZMMTPollingMgr_h

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMMTPollingMgr <ZMRoutableObject>
- (BOOL)hasPollCapability;
- (void)pollConflict:(BOOL)isConflict;
- (void)cleanUp;
- (void)closePollLaunchWindow;
- (BOOL)isWebViewPollEnabled;
- (BOOL)isPollWindowVisible;
- (void)updatePollWindow:(BOOL)showWindow pollUrl:(nullable NSString *)pollUrl;
- (void)makePollWindowFirstResponse;
- (void)reloadPollUI;
- (void)voteUserCountChanged;
- (void)onHostChanged:(int)inUserId;
- (void)onCoHostChanged:(int)inUserId;
- (void)updateCreateBOUI;
- (BOOL)isSplitParticipantsWhenCreateBO;
- (NSInteger)getParticipantsLimitPerRoomWhenCreateBO;
@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTPollingMgr_h */

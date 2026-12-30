//
//  IZMMTJoinMeetingMgr.h
//  VideoUI
//
//  Created by Javenlee.Li on 2024/7/29.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTWaingRoomTheme;
@class ZMUser;

@protocol IZMMTJoinMeetingMgr <ZMRoutableObject>

@property (nonatomic, strong, readonly) ZMMTWaingRoomTheme *theme;

- (BOOL)isWaitingRoomThemeConfigValid;

- (void)updateWaitingRoomTitleDescription;

#pragma mark - Silent mode (admit / switch)
- (void)admitSilentUser:(ZMUser *)user;
- (void)admitAllSilentUser;
- (void)switchSilentMode4User:(ZMUser *)zmUser action:(BOOL)enter;

@end

@protocol IZMMTWaitingRoomAppSession <NSObject>
- (void)destroy;
@end

@protocol IZMMTWaitingRoomAppDelegate <NSObject>
- (void)waitingRoomAppDidFail:(id<IZMMTWaitingRoomAppSession>)session;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTJoinMeetingMgrEx <ZMRoutableObject>

#pragma mark - Waiting room app
- (BOOL)isWaitingRoomAppAvailable;
- (nullable id<IZMMTWaitingRoomAppSession>)openWaitingRoomAppWithAppId:(NSString *)appId
                                                             container:(NSView *)container
                                                              delegate:(id<IZMMTWaitingRoomAppDelegate>)delegate;

@end

NS_ASSUME_NONNULL_END

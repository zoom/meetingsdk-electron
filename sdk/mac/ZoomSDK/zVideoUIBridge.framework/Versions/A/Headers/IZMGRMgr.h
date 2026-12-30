//
//  IZMGRMgr.h
//  zVideoUIBridge
//
//  Created by Francis Zhuo on 2024/7/23.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTBaseViewController;

typedef NS_ENUM(NSUInteger, ZMAssignGRUserAction)
{
    ZMAssignGRUserAction_unknow,
    ZMAssignGRUserAction_join,
    ZMAssignGRUserAction_leave,
};

/**
 * @router ZMMTShared
 */
@protocol IZMGRMgr <ZMRoutableObject>
- (nullable ZMMTBaseViewController *)newTransformViewControllerWithType:(ZMMTType)type;
- (void)onFeaturePrepare;
- (void)onTranstion;
- (void)onLeaveGreenRoom;
- (void)onLeaveGRByCountDown;
- (BOOL)isFirstJoinMeetingGreenRoomTransition;

@end

NS_ASSUME_NONNULL_END

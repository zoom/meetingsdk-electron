//
//  IZMLeaveMeetingMgr.h
//  VideoUIBridge
//
//  Created by Molay.Yu on 2023/12/26.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMLeaveMeetingWindow;

/**
 * @router ZMMTShared
 */
@protocol IZMLeaveMeetingMgr <ZMRoutableObject>

- (void)leaveWithoutComfirm:(BOOL)withFeedback;
- (void)endMeeting;
- (void)startDebrief;
- (void)leaveMeetingWindowDidEndButtonAction:(ZMLeaveMeetingWindow *)window;

- (void)PTAskConfToLeaveBeforeTerm:(BOOL)needConfirm;

@property (nonatomic, readonly, assign) BOOL canCloseMeetingWindow;
- (void)showLeaveWindowInCenter;
- (void)showLeaveWindowInCloseButton:(NSWindow *)window;
- (void)showLeaveWindowInScreen:(nullable NSScreen *)screen;
- (BOOL)isConfirming;
- (void)leaveMeetingByHardware;
@end

NS_ASSUME_NONNULL_END

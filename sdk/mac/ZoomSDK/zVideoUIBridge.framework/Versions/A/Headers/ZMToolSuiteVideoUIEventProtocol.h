//
//  ZMToolSuiteVideoUIEventProtocol.h
//  VideoUIBridge
//
//  Copyright © 2024 Zoom. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMToolSuiteVideoUIEventProtocol <NSObject>
@optional
- (void)onMeetingChatUnreadCountChanged:(NSUInteger)instType;
- (void)onMeetingViewTypeChanged:(NSUInteger)instType;
- (void)onChatWindowStatusChanged:(BOOL)bShow instType:(NSUInteger)instType;
- (void)onFullScreenModeChanged:(BOOL)bFullScreen instType:(NSUInteger)instType;
- (void)onDualFullScreenModeChanged:(BOOL)bFullScreen instType:(NSUInteger)instType;
- (void)onMyBoRosterCompleted;

@end

NS_ASSUME_NONNULL_END

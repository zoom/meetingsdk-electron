//
//  IZMMTMeetingInfoMgr.h
//  VideoUIBridge
//
//  Created by Molay Yu on 2025/11/3.
//  Copyright © 2025 zoom.us. All rights reserved.
//

#ifndef IZMMTMeetingInfoMgr_h
#define IZMMTMeetingInfoMgr_h

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMMTViewType.h>

NS_ASSUME_NONNULL_BEGIN

#define kZMMTMeetingTopBarInfoButtonAccessibilityID @"MeetingTopBarInfoButton"

@class ZMButton;

/**
 * @router ZMMTShared
 */
@protocol IZMMTMeetingInfoMgr <ZMRoutableObject>

- (void)showMeetingInfoFromButton:(nullable ZMButton *)sender positionView:(NSView *)positionView;
- (void)showMeetingEncryptionFromButton:(nullable ZMButton *)sender positionView:(NSView *)positionView;
- (void)showMeetingEncryptionCodeFromButton:(nullable ZMButton *)sender positionView:(NSView *)positionView;
- (void)showMeetingEncryptionCodeInScreen:(NSScreen *)screen;

- (BOOL)isMeetingInfoShow;
- (BOOL)isMeetingEncryptionShow;
- (BOOL)isMouseInsideEncryptionWindow;
- (BOOL)isMouseInsideMeetingInfoWindow;

- (void)closeMeetingInfo;
- (void)closeMeetingEncryption;
- (void)closeAllWindow;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTMeetingInfoMgr_h */

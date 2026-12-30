//
//  ZMMTRecordEventProtocol.h
//  VideoUI
//
//  Created by martin yu on 2024/11/4.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#ifndef ZMMTRecordEventProtocol_h
#define ZMMTRecordEventProtocol_h

NS_ASSUME_NONNULL_BEGIN

/**
 * @poster ZMMTEventPoster
 */
@protocol ZMMTRecordEventProtocol <NSObject>
- (void)onRecordPrivilegeChanged:(ZMUser *)zmUser;
- (void)onRecordErrorReceived:(int)errorCode confSession:(ZMConfSession *)confSession;
- (void)onRecordStatusChanged:(ZMConfSession *)confSession;
- (void)onCMRRecordTimeout:(ZMConfSession *)confSession;
- (void)notifyAutoStartRecord:(ZMConfSession *)confSession;
- (void)onReminderRecording:(ZMConfSession *)confSession;
- (void)onLocalRecordPermissionChanged:(ZMConfSession *)confSession;
@optional
- (void)onRecordingSalesAnalyticsStatusChanged:(ZMConfSession *)confSession;
@end

NS_ASSUME_NONNULL_END

#endif /* ZMMTRecordEventProtocol_h */

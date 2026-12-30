//
//  IZMMTMediaStreamDisclaimerMgr.h
//  VideoUIBridge
//
//  Copyright © 2026 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMMTMediaStreamDisclaimerMgr <ZMRoutableObject>

- (void)onCommonDiclaimerReceived:(NSString *)noticeId status:(int)noticeStatus;
- (void)onToastStatusUpdated:(NSString *)noticeId status:(int)noticeStatus;
- (void)onCommonNoticeReceived:(const CmmNoticeSet&)cmm_notice;
- (void)onCommonNoticeDeleted:(const CmmNoticeSet&)cmm_notice;
- (void)onRTMSMgrReady;

@end

NS_ASSUME_NONNULL_END

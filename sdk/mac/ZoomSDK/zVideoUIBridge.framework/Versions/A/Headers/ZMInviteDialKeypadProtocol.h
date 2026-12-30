//
//  ZMInviteDialKeypadProtocol.h
//  VideoUI
//
//  Created by Evelyn Wu on 8/14/23.
//  Copyright © 2023 zoom.us. All rights reserved.
//

#ifndef ZMInviteDialKeypadProtocol_h
#define ZMInviteDialKeypadProtocol_h

#import <Foundation/Foundation.h>
#import <Prism/ZMRoutableObject.h>
#import <zVideoUIBridge/ZMUIConstants.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMConfSession;
@class ZMUser;

/** @poster ZMEventPoster */
@protocol ZMInviteDialKeypadProtocol <NSObject>
@optional
- (void)onUserStatusChanged:(ZMUser *)user;
- (void)onDTMFKeypadClick:(nullable NSString*)key;

@end


/** @router ZMMTShared */
@protocol IZMInviteDialWndMgr <ZMRoutableObject>

- (BOOL)showKeypadIsEnable:(ZMUserID)userID confSession:(ZMConfSession *)confSession;
- (BOOL)keypadIsVisible:(ZMUserID)userID confSession:(ZMConfSession *)confSession;
- (void)showInviteKeypad:(ZMUserID)userID confSession:(ZMConfSession *)confSession;
- (void)hideKeypad:(ZMUserID)userID confSession:(ZMConfSession *)confSession;

- (BOOL)sendPhoneDTMFNumber:(nullable NSString*)numberKey userID:(ZMUserID)userID confSession:(ZMConfSession *)confSession;
- (BOOL)hangupPhoneCall:(ZMUserID)userID confSession:(ZMConfSession *)confSession;

- (void)onWaitingUserAdded:(nullable NSMutableArray<NSNumber *> *)userIds confSession:(ZMConfSession *)confSession;
- (void)onUserRosterChanged:(nullable NSMutableArray<ZMUser *> *)users;

@end

NS_ASSUME_NONNULL_END

#endif /* ZMInviteDialKeypadProtocol_h */

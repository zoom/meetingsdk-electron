//
//  IZMMTMergeMgr.h
//  VideoUIBridge
//
//  Created by Devl on 09/23/2026.
//  Copyright © 2026 Zoom. All rights reserved.
//

#import <AppKit/AppKit.h>
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMUser;
@protocol ZMRoutableObject;

/**
 * @router ZMMTShared
 */
@protocol IZMMTMergeMgr <ZMRoutableObject>
- (BOOL)canMergeToOrSeparateUser:(ZMUser *)user;
- (BOOL)canMergeToUser:(ZMUser *)user;
- (BOOL)canMergeUser:(ZMUser *)inUser toUser:(ZMUser *)toUser;
- (BOOL)isLegalUser:(ZMUser *)user;

- (void)closeMergeWindow;
- (void)showUIWithUser:(ZMUser *)user inScreen:(NSScreen *)screen;
- (void)showUIWithUser:(ZMUser *)user inScreen:(NSScreen *)screen atPoint:(NSPoint)point;

- (void)onHostBindTelUpdated:(ZMUser *)operateUser bindUser:(ZMUser *)bindUser isBind:(BOOL)isBind;
@end

NS_ASSUME_NONNULL_END

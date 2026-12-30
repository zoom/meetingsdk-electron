//
//  ZMNavigationUpdateCoordinator.h
//  zChatUI
//
//  Created by Devl on 08/01/2026.
//  Copyright © 2026 Zoom. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_OPTIONS(NSUInteger, ZMNavigationDirtyReason) {
    ZMNavigationDirtyReasonStructure  = 1 << 0,
    ZMNavigationDirtyReasonVisibility = 1 << 1,
    ZMNavigationDirtyReasonOrder      = 1 << 2,
    ZMNavigationDirtyReasonPin        = 1 << 3,
    ZMNavigationDirtyReasonLayout     = 1 << 4,
};

/// Coalesces navigation updates for ZMMainTabsMgr.
@interface ZMNavigationUpdateCoordinator : NSObject

/// Called with merged invalidation reasons.
@property (nonatomic, copy, nullable) void (^commitHandler)(ZMNavigationDirtyReason reasons);

/// Transactions are nestable.
- (void)beginTransaction;
- (void)invalidate:(ZMNavigationDirtyReason)reason;
- (void)endTransaction;

/// Commits pending updates immediately.
- (void)flushIfNeeded;

@end

NS_ASSUME_NONNULL_END

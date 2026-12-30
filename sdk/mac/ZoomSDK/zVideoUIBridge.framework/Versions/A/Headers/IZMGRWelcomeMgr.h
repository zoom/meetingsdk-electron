//
//  IZMGRWelcomeMgr.h
//  zVideoUIBridge
//
//  Copyright © 2026 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMGRWelcomeMgr <ZMRoutableObject>

/// No-op when the module is not loaded (caller gets nil from ZMMTSharedFor).
- (void)showWelcomeWindow;
- (void)closeWelcomeWindow;

@end

NS_ASSUME_NONNULL_END

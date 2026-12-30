//
//  NSWindow+ZMLoginYield.h
//  ZoomUnit
//
//  Copyright © 2026 zoom.us. All rights reserved.
//

#import <AppKit/AppKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface NSWindow (ZMLoginYield)

/// When YES, this window miniaturizes while the login window is shown and
/// deminiaturizes after login succeeds or the login window closes.
@property (nonatomic, assign) BOOL zm_shouldYieldToLoginWindow;

@end

NS_ASSUME_NONNULL_END

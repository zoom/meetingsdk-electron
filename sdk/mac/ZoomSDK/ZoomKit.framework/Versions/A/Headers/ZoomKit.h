#import <ZoomKit/CABackdropLayer.h>
#import <AppKit/AppKit.h>

NS_ASSUME_NONNULL_BEGIN

/// Returns a ZoomKit color for a Figma name or canonical token path, or nil
/// when the token does not exist or is not a color.
FOUNDATION_EXPORT NSColor * _Nullable ZKColorForToken(NSString *name);

/// Convenience form for Objective-C consumers, e.g. ZKColor(@"Border/neutral-weak").
#define ZKColor(name) ZKColorForToken((name))

NS_ASSUME_NONNULL_END

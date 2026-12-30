#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

/// Resolved as a class through Router; the sharing controls own the created view.
@protocol IZMLiveStreamIndicatorView <NSObject>
- (instancetype)initWithFrame:(NSRect)frame;
@property (nonatomic, strong) NSArray<NSImage *> *imageArr;
- (void)startAnimation;
- (void)stopAnimation;
@end

NS_ASSUME_NONNULL_END

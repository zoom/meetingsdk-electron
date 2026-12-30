#import <AppKit/AppKit.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @poster ZMEventPoster
 */
@protocol ZMWindowTouchEventsProtocol <NSObject>
@optional
- (void)onWindowTouchBegan:(NSWindow *)window screenPoint:(NSPoint)screenPoint;
@end

NS_ASSUME_NONNULL_END

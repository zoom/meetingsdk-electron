#import <Cocoa/Cocoa.h>

@class ZMMenu, ZMMenuItem;

NS_ASSUME_NONNULL_BEGIN

/// Stateless menu services resolved as a class through Router.
@protocol IZMMTTimerMenuMgr <NSObject>
+ (ZMMenu *)getSelectionMenu;
+ (void)prepareMenuForPopup:(nullable ZMMenu *)menu;
+ (NSImage *)arrowImageWithTintColor:(NSColor *)color size:(CGFloat)arrowSize;
@end

/** @poster ZMMTEventPoster */
@protocol ZMMTTimerMenuProtocol <NSObject>
- (void)timeRemainingSelected:(ZMMenuItem *)sender;
- (void)meetingDurationSelected:(ZMMenuItem *)sender;
@optional
- (void)billingHoursSelected:(ZMMenuItem *)sender;
@end

NS_ASSUME_NONNULL_END

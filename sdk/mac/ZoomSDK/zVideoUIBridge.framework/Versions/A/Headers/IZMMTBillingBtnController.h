#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

/// Resolved as a class through Router; the sharing controls own the created view.
@protocol IZMMTBillingBtnController <NSObject>
- (instancetype)initWithFrame:(NSRect)frame;
+ (BOOL)shouldShow;
- (void)updateBillingHours;
- (void)updateUI;
- (void)updateTopbarAppearance;
- (BOOL)isMenuShowing;
@end

NS_ASSUME_NONNULL_END

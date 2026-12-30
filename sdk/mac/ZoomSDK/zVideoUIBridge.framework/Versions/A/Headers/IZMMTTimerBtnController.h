#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

/// Resolved as a class through Router; the sharing controls own the created view.
@protocol IZMMTTimerBtnController <NSObject>
- (instancetype)initWithFrame:(NSRect)frame;
+ (BOOL)shouldShow;
@property (nonatomic, strong, nullable) NSColor *defaultTitleColor;
- (void)startTimer;
- (void)stopTimer;
- (void)updateTopbarAppearance;
- (BOOL)isMenuShowing;
@end

NS_ASSUME_NONNULL_END

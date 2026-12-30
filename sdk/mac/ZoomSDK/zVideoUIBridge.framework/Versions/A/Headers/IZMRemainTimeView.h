#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Resolved through Router and owned and cleaned up by the sharing controls.
@protocol IZMRemainTimeView <NSObject>
- (id)initWithFrame:(NSRect)frame;
- (void)setRemainTime:(int)seconds;
- (void)updateUI;
- (void)cleanUp;
@end

NS_ASSUME_NONNULL_END

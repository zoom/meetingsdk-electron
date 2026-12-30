#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Identifies an Apps window and controls its visibility in the meeting share picker.
@protocol ZMZappShareWindowMetadata <NSObject>

- (NSString *)getWindowId;
- (NSNumber *)needHideInShareCtrl;

@end

NS_ASSUME_NONNULL_END

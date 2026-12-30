#import <Prism/Prism.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMToolbarMoreMenuItemData : ZMTabItemData
@property (nullable, weak) id target;
@property (nullable) SEL action;

- (void)perfromActionIfNeeded;
@end

NS_ASSUME_NONNULL_END

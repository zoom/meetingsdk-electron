//
//  IZMMTTransitionViewController.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMMTTransitionViewController <NSObject>
@end

@class ZMMTBaseViewController;

@protocol IZMMTFailoverTransitionFactory <NSObject>
- (nullable ZMMTBaseViewController *)newViewControllerForCurrentLaunchReason;
@end

NS_ASSUME_NONNULL_END

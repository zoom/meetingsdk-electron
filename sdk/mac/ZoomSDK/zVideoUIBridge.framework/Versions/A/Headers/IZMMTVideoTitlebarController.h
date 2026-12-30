//
//  IZMMTVideoTitlebarController.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMMTVideoTitlebarController <NSObject>
@property (nonatomic, strong, nullable) NSViewController *meetingTabController;
@property (nonatomic, weak, nullable) NSViewController *infoTopbarViewController;
@end

NS_ASSUME_NONNULL_END

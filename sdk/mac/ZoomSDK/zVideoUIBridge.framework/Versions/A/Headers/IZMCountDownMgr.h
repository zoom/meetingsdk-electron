//
//  IZMCountDownMgr.h
//  zVideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTBaseViewController;

/**
 * @router ZMMTShared
 */
@protocol IZMCountDownMgr <ZMRoutableObject>
@property (nonatomic, readonly, assign) BOOL isInGreenRoomLeaveCountdown;

- (nullable ZMMTBaseViewController *)newViewControllerWithType:(ZMMTType)type;
- (void)startBackstageLeaveCountDown;
- (void)stopBackstageLeaveCountDown;
- (void)reloadCountDownUI;

@end

NS_ASSUME_NONNULL_END

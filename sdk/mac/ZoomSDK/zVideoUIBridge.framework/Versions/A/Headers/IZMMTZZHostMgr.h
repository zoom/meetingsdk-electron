//
//  IZMMTZZHostMgr.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMMTZZHostMgr <ZMRoutableObject>
- (void)onConfReady;
- (void)syncState;
- (void)handleDeviceCommand:(NSDictionary *)payload;
@end

NS_ASSUME_NONNULL_END

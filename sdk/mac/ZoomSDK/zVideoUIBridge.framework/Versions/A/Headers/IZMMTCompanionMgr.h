//
//  IZMMTCompanionMgr.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTBaseViewController;

@protocol IZMMTCompanionViewController <ZMRoutableObject>
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTCompanionMgr <ZMRoutableObject>
- (nullable ZMMTBaseViewController<IZMMTCompanionViewController> *)newViewControllerWithType:(ZMMTType)type;
@end

NS_ASSUME_NONNULL_END

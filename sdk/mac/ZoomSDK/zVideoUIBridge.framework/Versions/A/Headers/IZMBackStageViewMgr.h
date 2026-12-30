//
//  IZMBackStageViewMgr.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMBackStageViewController <ZMRoutableObject>
@property (nonatomic, readonly) BOOL isInViewShareMode;
- (void)onConfReady;
- (void)onSwitch2ViewShareMode:(BOOL)toShareMode;
- (BOOL)isViewingShare;
- (NSString *)contentModeDescription;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMBackStageViewMgr <ZMRoutableObject>
- (ZMMTVideoViewController<IZMBackStageViewController> *)newViewControllerWithType:(ZMMTType)type;
@end

NS_ASSUME_NONNULL_END

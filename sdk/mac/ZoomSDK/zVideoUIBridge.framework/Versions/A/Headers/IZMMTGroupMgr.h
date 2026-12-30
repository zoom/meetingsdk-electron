//
//  IZMMTGroupViewMgr.h
//  VideoUIBridge
//
//  Created by Devl on 2022/11/1.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTVideoViewController;

@protocol IZMMTGroupViewController <ZMRoutableObject>
- (NSArray *)getVideoArrayForRecording;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTGroupMgr <ZMRoutableObject>
- (nullable __kindof ZMMTVideoViewController<IZMMTGroupViewController> *)newViewControllerWithType:(ZMMTType)type;
- (nullable __kindof ZMMTVideoViewController<IZMMTGroupViewController> *)getViewControllerWithType:(ZMMTType)type;
- (BOOL)enableEnterGroupMode;
- (BOOL)hasAnyGroupViewShowing;
- (void)switch2GroupModeForPinIfNeed;
- (void)switch2GroupModeForSpotlightIfNeed;
@end

NS_ASSUME_NONNULL_END

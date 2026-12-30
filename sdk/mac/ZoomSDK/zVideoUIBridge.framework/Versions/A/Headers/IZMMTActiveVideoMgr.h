//
//  IZMMTActiveVideoMgr.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN


@protocol IZMMTActiveVideoViewController<ZMRoutableObject>
@property (nonatomic, assign) NSEdgeInsets paddingRatio;//0~1

- (void)updateVideoUsers;
- (ZMUserID)getDisplayingRealUserID;

- (void)updateRemoteCameraController;

- (void)resetKeypadTitle:(BOOL)isShow;

- (NSSize)videoViewSize;
@end


/**
 * @router ZMMTShared
 */
@protocol IZMMTActiveVideoMgr <ZMRoutableObject>
- (ZMMTVideoViewController<IZMMTActiveVideoViewController> *)newViewControllerWithType:(ZMMTType)type;
- (ZMMTVideoViewController<IZMMTActiveVideoViewController> *)getViewControllerWithType:(ZMMTType)type;
- (void)resetKeypadTitle:(BOOL)isShow;
@end

NS_ASSUME_NONNULL_END

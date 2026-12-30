//
//  IZPConfLayoutMgr.h
//  VideoUIBridge
//
//  Created by martin.yu on 12/16/22.
//

#ifndef IZPConfLayoutMgr_h
#define IZPConfLayoutMgr_h

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZPConfLayoutMgr <ZMRoutableObject>
- (CGFloat)getToolBarViewHeight;
- (CGFloat)getTitleBarViewHeight;
- (NSPoint)calcWindowPoint:(NSWindow *)window baseWindow:(nullable NSWindow *)baseWindow baseScreen:(nullable NSScreen *)screen;
- (NSSize)getWallViewLeftRightMargin;
- (NSSize)getWallViewResizingTopBottomMargin:(NSWindow *)window;
- (NSRect)getSharingViewVideoRectInSharingView:(NSRect)sharingViewRect withWindow:(NSWindow *)window;
@end

NS_ASSUME_NONNULL_END

#endif /* IZPConfLayoutMgr_h */

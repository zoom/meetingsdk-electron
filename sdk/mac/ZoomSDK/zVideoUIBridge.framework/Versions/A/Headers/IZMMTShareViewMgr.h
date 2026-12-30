//
//  IZMMTShareViewMgr.h
//  VideoUIBridge
//
//  Created for ShareViewMgr modularization.
//  Copyright © 2025 zoom.us. All rights reserved.
//

#ifndef IZMMTShareViewMgr_h
#define IZMMTShareViewMgr_h

#import <zVideoUIBridge/IZMMTSharingViewController.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMConfSharingViewControllerBase;
@protocol IZMMTProctoringSideBySideSharingViewController;

/**
 * @router ZMMTShared
 */
@protocol IZMMTShareViewMgr <ZMRoutableObject>
@property (nonatomic, readonly) BOOL isManualExitFullscreen;

/// Create share view controller
/// @param type View type
/// @return View controller instance
- (nullable id<IZMMTSharingViewController>)newShareViewControllerWithType:(ZMMTType)type;

/// Return the share view controller already cached for the type.
/// Nil when that type has not been created. Does not create a new instance.
- (nullable id<IZMMTSharingViewController>)getViewControllerWithType:(ZMMTType)type;

- (nullable ZMConfSharingViewControllerBase<IZMMTProctoringSideBySideSharingViewController> *)newProctoringViewController;

- (void)onGainRemoteControl;
- (void)onStopRemoteControl;
- (BOOL)amIControllingAnyUser;
- (void)onWatchOnlyAnnotationChanged;

- (void)onWindowDidEnterFullScreen:(NSWindow *)window;
- (void)onWindowWillExitFullScreen:(NSWindow *)window;
- (void)onWindowDidExitFullScreen:(NSWindow *)window;
- (void)onWindowDidResize:(NSWindow *)window;
- (void)onWindowDidMove:(NSWindow *)window;
- (BOOL)amIHasPrivlegeWithType:(ZMMTType)type;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTShareViewMgr_h */

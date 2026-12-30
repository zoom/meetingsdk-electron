//
//  IZMAuxUIMgr.h
//  VideoUIBridge
//
//  Created by Peter Xu on 2024/4/5.
//

#ifndef IZMAuxUIMgr_h
#define IZMAuxUIMgr_h

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMUIConstants.h>

@class ZMMTWindow;
@class ZMMTVideoViewController;
@class ZMMTBaseViewController;
@class ZMShareSource;
@class ZMUser;
@class ZMConfSession;
@protocol IZMMTDocViewController;

/**
 * @router ZMMTShared
 */
@protocol IZMAuxUIMgr <ZMRoutableObject>
- (void)enterFullScreen;
- (void)exitFullScreen;
- (BOOL)isFullScreen;
- (BOOL)toggleFullScreen;
- (void)toggleFullScreenWithAXFeedback;
- (void)toggleFloatOnTop;
- (BOOL)enableEnterFullScreen;

- (void)startVideo;
- (void)stopVideo;
- (void)relayoutUI;
- (void)try2UpdateAuxWindowScreenPosition;
- (void)captureMainWindowStateForShareTransition;
- (void)syncWindowStateWithMainWindowForShareTransition;
- (void)restoreWindowStateAfterShareTransition;
- (void)beginUpdateContentMode;
- (void)endUpdateContentMode;
- (void)updateContentMode;
- (void)switch2SilentModeAction:(BOOL)toSilent;
- (void)destroyAllRenders;

- (BOOL)isWindowShowingSharing;
- (BOOL)isWindowShowingCustomMode;
- (BOOL)isWindowShowingDynamic;
- (BOOL)isWindowShowingActiveVideo;
- (BOOL)isWindowShowingVideo;
- (BOOL)isWindowShowingGroupMode;
- (BOOL)isWindowShowingGallery;
- (BOOL)isWindowShowingWhiteboard;
- (BOOL)isWindowShowingDoc;
- (BOOL)isWindowShowingComputeAudioSharing;
- (BOOL)isWindowVisible;
- (BOOL)isInWallVideo4SendingSharing;
- (BOOL)isWallViewMode;
- (BOOL)isDynamicViewDualMode;

- (BOOL)isPreferWallViewMode;
- (BOOL)isPreferSpeakerViewMode;
- (BOOL)isPreferDynamicViewMode;
- (BOOL)isPreferBestFitViewMode;
- (BOOL)isAble2ToggleWallViewMode;
- (BOOL)isAble2ToggleDynamicViewMode;
- (void)preferWallViewMode;
- (void)preferSpeakerViewMode;
- (void)preferDynamicViewMode;
- (void)preferBestFitViewMode;

- (ZMMTContentType)contentType;
- (nullable NSString *)contentModeDescription;

- (void)showAuxFitbar;
- (void)hideAuxFitbar;

- (nullable __kindof ZMMTWindow *)auxWindow;
- (nullable NSView *)videoSplitView;
- (nullable ZMShareSource *)showingShareSource;
- (nullable NSArray<ZMUser *> *)galleryUsersForSave;
- (nullable ZMMTBaseViewController<IZMMTDocViewController> *)docViewController;

- (void)onThumbnailShowingStatusChanged;
- (void)onEmbedThumbnailViewController:(nullable ZMMTVideoViewController *)thumbnailViewController;

@end
#endif /* IZMAuxUIMgr_h */

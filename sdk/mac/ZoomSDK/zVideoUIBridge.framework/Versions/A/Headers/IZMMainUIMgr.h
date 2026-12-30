//
//  IZMMainUIMgr.h
//  VideoUI
//
//  Created by martin.yu on 9/8/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#ifndef IZMMainUIMgr_h
#define IZMMainUIMgr_h

/**
 * @router ZMMTShared
 */
@protocol IZMMainUIMgr <ZMRoutableObject>
@property (nonatomic, readonly, assign) BOOL isWindowShowingCaptions;

- (NSWindow *)confWindow;
- (NSRect)getWindowRect;
- (NSScreen *)getWindowScreen;
- (BOOL)isWindowVisible;
- (void)windowDidDeminiaturize;
- (NSRect)getMainViewRectInScreen;
- (void)relayoutUI;
- (void)updateTouchBar;

- (BOOL)isPreferWallViewMode;
- (BOOL)isPreferDynamicViewMode;
- (BOOL)isPreferBestFitViewMode;
- (BOOL)isPreferSpeakerViewMode;
- (void)preferWallViewMode;
- (void)preferBestFitViewMode;
- (void)preferDynamicViewMode;
- (void)preferSpeakerViewMode;
- (void)restoreVideoViewIfNeeded;
- (void)updateVideoContentMode;

// ToolSuite
- (BOOL)isAble2EnterFullscreen;
- (BOOL)isAble2EnterMinimalVideo;
- (BOOL)toggleFullScreen;
- (void)enterFullScreen;
- (void)exitFullScreen;
- (void)bringWindowToFront;

- (BOOL)isSpeakerViewMode;
- (BOOL)isWallViewMode;
- (BOOL)isDynamicViewMode;
- (BOOL)isFullScreen;
- (BOOL)isPSLViewMode;
- (BOOL)isInSwapShareMode;

- (BOOL)isWindowShowing;
- (BOOL)isWindowShowingVideoView;

- (BOOL)isWindowShowingSharing;
- (BOOL)isWindowShowingSharingOnly;
- (BOOL)isWindowShowingSideBySide;
- (BOOL)isWindowShowingThumbnail;
- (BOOL)isWindowShowingCustomMode;
- (BOOL)isWindowShowingDynamicView;
- (BOOL)isWindowShowingActiveVideo;
- (BOOL)isWindowShowingActiveOrGroupMode;
- (BOOL)isWindowShowingVideo;
- (BOOL)isWindowShowingWhiteboard;
- (BOOL)isWindowShowingDoc;
- (BOOL)isWindowShowingComputeAudioSharing;
- (BOOL)isWindowShowingZappImmersive;

- (BOOL)isReceivingSharing2MainWnd;

- (void)toggleShowVideoWhenSharing;
- (NSView *)sharingViewContainer;
- (void)setNeedsSendAttendeeLayout:(BOOL)delay;
- (BOOL)shouldAttendeeFollowSharingViewSwitchLayout;

- (BOOL)canMergePopoutWindowToMainWindow;

- (NSString *)accessibilityHelpForTab:(NSView*)view;

- (ZMUserID)getDisplayingRealUserID;

- (void)beginUpdateVideoContentMode;
- (void)endUpdateVideoContentMode;
- (void)onSwitch2ViewMode:(ZMMTVideoLayoutMode)mode;
- (void)toggleFullScreenWithAXFeedback;

@end

#endif /* IZMMainUIMgr_h */

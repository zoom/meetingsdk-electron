//
//  IZMFitMgr.h
//  VideoUI
//
//  Created by martin.yu on 9/13/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#ifndef IZMFitMgr_h
#define IZMFitMgr_h

NS_ASSUME_NONNULL_BEGIN

@class ZMMenuItem, ZMToolBarComponent;
@protocol ZMToolBarComponentDelegate;

@protocol IZMFitToolBarMenuItemStubComponent <NSObject>
- (nullable ZMMenuItem *)generateFocusModeMenuItem;
- (nullable ZMMenuItem *)generateShareSpotlightMenuItem;
- (nullable ZMMenuItem *)generateWaterMarkMenuItem;
- (nullable ZMMenuItem *)generateWaterMarkVideoMenuItem;
- (nullable ZMMenuItem *)generateWaterMarkShareMenuItem;
- (nullable ZMMenuItem *)generateProductionStudioMenuItem;
- (nullable ZMMenuItem *)generateShowHideVideoPanelMenuItem;
- (nullable ZMMenuItem *)generateShowMeetingControlsMenuItem;
- (nullable NSArray<ZMMenuItem *> *)generateAVShareMenuItems;
- (nullable ZMMenuItem *)generateMeetingInfoMenuItem;
- (nullable ZMMenuItem *)generateEndMeetingMenuItem;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMFitMgr <ZMRoutableObject>

/// Registers a Fit toolbar component.  VideoUI owns the component order; a
/// feature module only supplies an identifier and its component instance.
- (void)registerFitToolbarComponent:(ZMToolBarComponent *)component;
- (void)registerFitToolbarComponent:(ZMToolBarComponent *)component completion:(nullable dispatch_block_t)completion;
- (void)unregisterFitToolbarComponentWithIdentifier:(NSString *)identifier;
- (nullable ZMToolBarComponent *)fitToolbarComponentWithIdentifier:(NSString *)identifier;

- (void)updateComponentWithContentId:(NSString *)contentId;
- (void)updateComponentWithContentId:(NSString *)contentId needRelayout:(BOOL)needRelayout;
- (void)updateAudio;
- (void)setRemainTime:(int)inTime;
- (void)updateRemainTimeView;
- (void)updateQA;
- (void)updateRoomControllerButton;
- (void)updateBOBroadcastViewAndRelayout;
- (void)onBOConfigDataChanged;
- (void)updateLiveStreamIndicator;

// ToolSuite
- (void)showToolbarWindow;
- (void)hideToolbarWindow;
- (void)showFitWindow;
- (void)hideFitWindow;

- (BOOL)isToolbarShowing;

- (void)showCCTip:(NSString *)tipString;
- (void)hideCCTip;
- (void)requestHideToolbarAnimate;
- (void)updateLIDIndicator;
- (void)updateRecordingIndicator;
- (void)updateUI;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMFitMgr_h */

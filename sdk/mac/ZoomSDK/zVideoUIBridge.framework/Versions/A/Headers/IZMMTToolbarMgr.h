//
//  IZMMTToolbarMgr.h
//  VideoUI
//
//  Created by martin.yu on 9/13/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#ifndef IZMMTToolbarMgr_h
#define IZMMTToolbarMgr_h

// Toolbar
#define ZMMTToolbarHeight 58
#define ZMMTToolbarContentMargin 4

// Fitbar
#define ZMMTFitbarHeight 58
#define ZMMTFitbarContentHeight 54
#define ZMMTFitbarContentMarginTopBottom 2
#define ZMMTFitbarContentMarginLeftRight 2

NS_ASSUME_NONNULL_BEGIN

@class ZMToolBarComponent, ZMMTBaseViewController;

/**
 * @router ZMMTShared
 */
@protocol IZPConfToolbarController <ZMRoutableObject>
@property (nonatomic, assign) BOOL isLeavingMeeting;

- (nullable __kindof NSView *)buttonWithContentId:(NSString *)contentId;
- (nullable __kindof NSView *)buttonWithContentId:(NSString *)contentId needMoreButton:(BOOL)needMoreButton;
- (nullable ZMToolBarComponent *)componentWithContentId:(NSString *)contentId;
- (nullable ZMToolBarComponent *)centerToolbarComponentWithIdentifier:(NSString *)identifier;
- (void)updateButtonWithContentId:(NSString *)contentId;
- (void)updateButtonWithContentId:(NSString *)contentId needRelayoutUI:(BOOL)needRelayoutUI;
- (void)updateButtonWithContentId:(NSString *)contentId needRelayoutUI:(BOOL)needRelayoutUI needDelay:(BOOL)needDelay;

- (BOOL)try2ShowToolbar;

- (void)updateAudio;
- (void)updateAudioCloseMenu;

- (void)closeVideoOptionMenu;
- (void)closeBOMenu;
- (void)closeSupportMenu;
- (void)closeSecurityControlMenu;
- (void)closeShareMenu;

- (void)showCCTip:(NSString *)tipString;
- (void)hideCCTip;
- (void)onCCFirstMsgReceived;
- (void)waitListMsgReceived;
- (void)setBOUnsignedUserCount:(int)inCount;
- (void)updateBOButton:(BOOL)withTip;
- (void)updateZAppBadge:(NSUInteger)count;
- (void)showRecordErrorBadge;
- (void)startParticipantFlashTimer;
- (void)stopParticipantFlash;
- (void)userJoinById:(int)userID;
- (void)userLeftById:(int)userID;
- (void)showUSBDeviceTip:(NSString *)deviceName micId:(NSString *)micID spkId:(NSString *)spkID;
- (void)closeUSBDeviceTip;
- (void)updateUI;

@end

#define kToolbarFirstShowTime 8
#define kToolbarDefaultShowTime 4
#define kToolbarHoveredShowTime 10

/**
 * @router ZMMTShared
 */
@class ZMMTBaseViewController;
@protocol IZMMTToolbarMgr <ZMRoutableObject>
@property (nonatomic, retain, readonly, nullable) ZMMTBaseViewController<IZPConfToolbarController> *toolbarController;
@property (nonatomic, assign, readonly) BOOL needShowUserInfo;

- (void)initUI;
- (nullable NSView *)getButtonContainer;
- (BOOL)isToolbarHidden;
- (void)relayoutUI;
- (void)onMouseEntered:(NSView *)view;
- (void)onMouseMoved:(NSView *)view;
- (void)onMouseExited:(NSView *)view;
- (void)showToolbar:(int)inTimeInterval;
- (void)hideToolbar;
- (void)hideAllTips;
- (void)closeVideoOptionMenu;
- (void)updateToolbarShowing:(BOOL)notAllowAutoHidden;
- (void)switch2Sharing:(BOOL)flag status:(BOOL)isSending;
- (void)onPTSIPCallStatusChanged;
- (void)updateHost;
- (void)becomeHostCoHost;
- (void)loseHostCoHost;
- (void)otherUserBecomeOrLoseHostCoHost;
- (void)onUserUpdated;
- (void)onSwitchMinimalVideoMode:(BOOL)toMinimal;
- (void)onSwitchSilentMode:(BOOL)toSilent;

/// Registers a center-toolbar component.  The component identifier is the
/// contract between a feature module and VideoUI's layout policy.
- (void)registerToolbarComponent:(ZMToolBarComponent *)component;
- (void)registerToolbarComponent:(ZMToolBarComponent *)component completion:(nullable dispatch_block_t)completion;
- (void)unregisterToolbarComponentWithIdentifier:(NSString *)identifier;
- (void)tryToPinComponentWithContentId:(NSString *)contentId;

/// Registers a left-toolbar component (e.g. Audio Companion Mic/Speaker).
/// Preferred order is Audio → Mic → Speaker → Video → companion leave/enter.
- (void)registerLeftToolbarComponent:(ZMToolBarComponent *)component;
- (void)registerLeftToolbarComponent:(ZMToolBarComponent *)component completion:(nullable dispatch_block_t)completion;

//Telemetry
- (NSArray<NSString*>*)visibleItems;
- (NSArray<NSString*>*)moreMenuItems;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTToolbarMgrEx <ZMRoutableObject>
@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTToolbarMgr_h */

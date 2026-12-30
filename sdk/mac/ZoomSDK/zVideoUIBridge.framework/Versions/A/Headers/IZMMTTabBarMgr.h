//
//  IZMMTTabBarMgr.h
//  VideoUIBridge
//
//  Created by Yutong.Xiu on 2024/1/4.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#ifndef IZMMTTabBarMgr_h
#define IZMMTTabBarMgr_h

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMMTViewType.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMShareSource;
@class ZMMTBaseViewController;
@protocol IZMMTSharingViewController;
@protocol IZMMTWhiteboardViewController;
@class ZMMenu;
@class ZMPigment;
@class ZMMTTabBarTabStorage;
@class ZPConfSharingMainViewController;
@class ZMConfSharingViewControllerBase;
@class ZMConfSession;
@class ZMMTTabPopoutRendererContext;
@class ZMMTTabCommonMenuHelper;

@protocol IZMMTDocViewController;

typedef NS_ENUM(NSUInteger, ZMMTTabType) {
    ZMMTTabTypeUnknown = 0,
    ZMMTTabTypeMeeting,
    ZMMTTabTypeViewShare,
    
    ZMMTTabTypeProctorViewShare,
    ZMMTTabTypeProctorSideBySide,
    
    // Send Share
    ZMMTTabTypeSlideShare,
    ZMMTTabTypeScreenShare,
    ZMMTTabTypeCameraShare,
    ZMMTTabTypeVideoFileShare,
    
    ZMMTTabTypeWhiteboard,
    ZMMTTabTypeDocShare,
    ZMMTTabTypeZAppCollaborate,
    ZMMTTabTypeZAppImmersive,
    ZMMTTabTypeComputerAudioShare,
    ZMMTTabTypeImmersiveShare,
    ZMMTTabTypeBackstageMS,
    ZMMTTabTypeBackstageBS,
};

typedef NS_ENUM(NSUInteger, ZMMTTabStyle) {
    ZMMTTabStyleLegacy = 0,
    ZMMTTabStyleNew
};

extern NSString * const kMeetingTabKeyPrefix;
extern NSString * const kViewShareTabKeyPrefix;

extern NSString * const kProctorViewShareTabKeyPrefix;
extern NSString * const kProctorSideBySideTabKeyPrefix;
extern NSString * const kImmersiveTabKeyPrefix;

extern NSString * const kSlidesShareTabKeyPrefix;
extern NSString * const kScreenShareTabKeyPrefix;
extern NSString * const kCameraShareTabKeyPrefix;
extern NSString * const kVideoFileShareTabKeyPrefix;

extern NSString * const kWhiteboardTabKeyPrefix;
extern NSString * const kZAppCollaborateTabKeyPrefix;
extern NSString * const kZAppImmersiveTabKeyPrefix;
extern NSString * const kZoomDocShareTabKeyPrefix;
extern NSString * const kComputerAudioTabKeyPrefix;
extern NSString * const kBackStageMainScreenTabKeyPrefix;
extern NSString * const kBackStageViewScreenTabKeyPrefix;

@protocol IZMMTTabItem <ZMRoutableObject>
@property (nonatomic, strong, nullable, readonly) ZMShareSource *zmShareSource;
@end

@protocol IZMMTTabBarMgr <ZMRoutableObject>

@property (nonatomic, assign, readonly) BOOL isTabEnabled;
@property (nonatomic, assign, readonly) BOOL isTabShowing;
@property (nonatomic, strong, readonly) id<IZMMTTabItem> selectedTabItem;
@property (nonatomic, strong, readonly) id<IZMMTTabItem> lastUserSelectedTabItem;
@property (nonatomic, assign) ZMMTType viewL1Type;
@property (nonatomic, weak) ZMMTBaseViewController<IZMMTSharingViewController> *viewShareViewController;
@property (nonatomic, weak) ZMMTBaseViewController<IZMMTWhiteboardViewController> *whiteboardViewController;
@property (nonatomic, weak) ZMMTBaseViewController<IZMMTDocViewController> *docViewController;
@property (nonatomic, strong, readonly) ZMMTTabBarTabStorage *tabStorage;
@property (nonatomic, strong, readonly) ZMConfSession *confSession;
@property (nonatomic, strong, readonly) ZMMTTabCommonMenuHelper *commonOptionMenuHelper;
@property (nonatomic, assign, readonly) ZMMTTabStyle tabStyle;

// tab type
- (ZMMTTabType)typeOfTabItem:(id<IZMMTTabItem>)item;

// tab selection
- (void)selectTabItemByType:(ZMMTTabType)tabType;
- (void)selectTabItem:(id<IZMMTTabItem>)tabItem;
- (void)selectZappCollaborateTab;

- (NSUInteger)tabCount;
- (BOOL)isMeetingTabSelected;
- (BOOL)isImmersiveTabSelected;
- (BOOL)isProctorViewShareTabSelected;
- (BOOL)isProctorSideBySideTabSelected;
- (BOOL)isReceiveShareTabSelected;

- (BOOL)isSendSlidesTabSelected;
- (BOOL)isSendScreenTabSelected;
- (BOOL)isSendCameraTabSelected;
- (BOOL)isSendVideoFileTabSelected;

- (BOOL)isWhiteboardTabSelected;
- (BOOL)isZAppCollaborateTabSelected;
- (BOOL)isZAppImmersiveTabSelected;
- (BOOL)isSendZoomDocTabSelected;
- (BOOL)isComputerAudioTabSelected;
- (BOOL)isBackstageShareSourceSelected;
- (BOOL)isBackstageAudioShareSelected;
- (BOOL)isBackstageMainScreenSelected;
- (BOOL)isBackstageShareScreenSelected;
- (BOOL)isNonScreenShareTabSelected;

// for dual mode
- (ZMShareSource * _Nullable)getShareSourceForSelectedTab;
- (ZMShareSource * _Nullable)getShareSourceForSelectedTabWithCompatibleStream:(BOOL)withCompatibleStream;

// menu
- (BOOL)canShowReceiveShareMenu;
- (ZMMenu * _Nullable)getReceiveShareMenu;

- (BOOL)canShowWhiteboardMenu;
- (ZMMenu * _Nullable)getWhiteboardMenu;

- (BOOL)canShowDocMenu;
- (ZMMenu * _Nullable)getDocMenu;

- (BOOL)isTipOrMenuShowing;
- (void)closeAllMenus;
- (void)closeMenuForShareSource:(ZMShareSource *)source;

- (BOOL)canShowVideoPanelMenuItem;
- (BOOL)canShowVideoPanelMenuItemForWindow:(NSWindow *)window;
- (ZMMenu *)getMenuForTabItem:(id<IZMMTTabItem>)tabItem;

// pop out
- (NSWindow *)tabAttachedWindow;
- (BOOL)isWhiteboardPoppedOut;

// reload
- (BOOL)reloadData;
- (BOOL)safetyReloadData:(BOOL)asyncReload;
- (void)destroyAllRenders;
- (void)selectTabWithHighestPriorityIgnoreExclusive:(BOOL)ignoreExclusive;

// title
- (void)updateWindowTitle:(NSString * _Nullable)title;

// tip
// FIXME: yutong - make it more common for future use
- (void)showSwitchToFitToWindowTip;
- (void)hideSwitchToFitToWindowTip;

- (void)showSwitchToOriginalSizeTip;
- (void)hideSwitchToOriginalSizeTip;

- (void)showFollowPresenterPointerTip;
- (void)hideFollowPresenterPointerTip;

- (void)hideNewViewShareTip;
- (void)updateNewViewShareTip;

- (void)hideAllTips;

- (void)showToolbar;

// for logger
- (NSArray<id<IZMMTTabItem>> *)getShowingTabItems;
- (BOOL)isMainScreen;
- (BOOL)isAuxScreen;

- (void)logCurrentTabStateIfNeeded;

// background subscription
- (void)initBackgroundSubscribeIfNeeded;
- (void)stopBackgroundSubscriptionIfNeeded;

// recording
- (BOOL)hasPopoutAllScreenShares;
- (id<IZMMTSharingViewController> _Nullable)latestShareViewControllerForMainScreen;

// Workaround: common might return a wrong share id when receiving the share, therefore we need to update those ids sooner or later
- (void)updateWhiteboardShareId;

// new tab style
- (BOOL)needShowTabGap;
- (CGFloat)tabGapSize;
- (BOOL)isShowingNewStyleSpotlightedTab;
- (void)updateTabStyle;

@end

@protocol IZMMTTabBarEvent <NSObject>

@optional
- (void)tarBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr onTabEnabledStateChangedTo:(BOOL)isEnabled;
- (void)tabBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr onTabVisibleStateChangedTo:(BOOL)isVisible;
- (void)tarBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr onTabShareSourceChange:(ZMShareSource *)shareSource;
- (void)onTabUpdateForTarBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr;
- (void)tabBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr willSelectTab:(id<IZMMTTabItem>)nextTabItem fromTab:(id<IZMMTTabItem>)currentTabItem;
- (void)tabBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr didSelectTab:(id<IZMMTTabItem>)tabItem;

- (void)tabBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr onStyleChangedTo:(ZMMTTabStyle)tabStyle;
- (void)tabBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr onSpotlightShowingStyleChangedTo:(BOOL)isShowing;
- (void)onVideoFrameChangedForTabBarMgr:(id<IZMMTTabBarMgr>)tabBarMgr;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTTabBarMgr_h */

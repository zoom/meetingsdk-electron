//
//  ZMDynamicTabItemMgr.h
//  zChatUI
//
//  Created on 2025/11/18.
//  Copyright © 2025 Zoom. All rights reserved.
//

#import <PTUIBridge/ZMViewMgr.h>
#import <PTUIBridge/IZMMainTabsLifeCycle.h>
#import <zUnifyWebViewApp/ZMUnifyWebViewProtocol.h>
#import <zUnifyWebViewApp/ZMUnifyWebViewDefine.h>
#import <zChatComponent/ZMWebViewContainerView.h>
#import <zPTUIEx/ZMDynamicTabData.h>

NS_ASSUME_NONNULL_BEGIN

/// Server-driven tab badge type.
typedef NS_ENUM(NSInteger, ZMDynamicTabBadgeType) {
    ZMDynamicTabBadgeTypeNone  = 0,
    ZMDynamicTabBadgeTypeNew   = 1,
    ZMDynamicTabBadgeTypeBeta  = 2,
    ZMDynamicTabBadgeTypeTrial = 3,
};

@interface ZMDynamicTabItemMgr : ZMTabItemMgr <ZMWebViewContainerViewDelegate>

//MARK: - Dynamic Tab Properties
@property (nonatomic, assign, readonly) BOOL isRegistered;
@property (nonatomic, assign, readonly) BOOL isIconReady;
@property (nonatomic, strong, readonly) ZMDynamicTabData *tabData;

/// Server-driven visibility. zApps are always enabled.
@property (nonatomic, assign) BOOL enable;

@property (nonatomic, copy, readonly) NSString *tabId;

/// Updates a tab or zApp menu icon's appearance variant.
- (void)setAppearanceIcon:(NSImage *)icon forDarkMode:(BOOL)darkMode;

/// Updates a non-App tab's selected icon.
- (void)setSelectedIcon:(nullable NSImage *)icon;

//MARK: - WebView Container
@property (nonatomic, strong, readonly) ZMWebViewContainerView *webViewContainer;
/// Set before `viewDidLoad` to customize the webview configuration.
@property (nonatomic, copy, nullable) ZMWebViewConfigurationBlock webViewConfigurationCustomizer;

//MARK: - Initialization
- (instancetype)initWithTabData:(ZMDynamicTabData *)tabData
              autoRegisterOnInit:(BOOL)autoRegisterOnInit;

/// Applies manager side effects after tab data changes.
- (void)tabDataDidChange:(ZMDynamicTabDataChange)changes;

/// Starts the one-time zApp icon download when the tab becomes visible.
- (void)triggerIconDownloadIfNeeded;

//MARK: - ZApp Icon Sink
/// Updates the zApp icon from the dynamic-tab icon sink.
- (void)setZAppIcon:(nullable NSImage *)image
      useTitleColor:(BOOL)useTitleColor;

//MARK: - Registration
- (void)registerToTabCenter;
- (void)unregisterFromTabCenter;

//MARK: - WebView Control
- (BOOL)loadWebView;
- (void)releaseWebView;
- (void)tearDownForRemoval;

@end

NS_ASSUME_NONNULL_END

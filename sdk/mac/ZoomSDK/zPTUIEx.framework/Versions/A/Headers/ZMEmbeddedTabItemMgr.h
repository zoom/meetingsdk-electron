//
//  ZMEmbeddedTabItemMgr.h
//  ChatUI
//
//  Created by fistice on 2024-03-26.
//  Copyright © 2024 Zoom. All rights reserved.
//

#import <PTUIBridge/ZMViewMgr.h>
#import <zUnifyWebViewApp/ZMUnifyWebViewProtocol.h>
#import <zUnifyWebViewApp/ZMUnifyWebViewDefine.h>
#import <zUnifyWebViewApp/ZMUnifyWebDataStoreHelper.h>
#import <zUnifyWebViewApp/ZMUnifyWebViewService.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMEmbeddedTabItemMgr : ZMTabItemMgr <ZMUnifyWebViewDelegate>

@property (nonatomic, strong, nullable) id<ZMUnifyWebViewProtocol> webview;
@property (nonatomic, strong) NSView *webViewContainer;
@property (nonatomic, assign) BOOL webViewLoaded;
@property (nonatomic, assign) BOOL docPageLoaded;

@property (nonatomic, readonly) NSString *webviewID;
@property (nonatomic, assign) ZMAppType appType;
@property (nonatomic, readonly, nullable) NSString *getHomePageURL;
@property (nonatomic, readonly, nullable) NSString *userAgentSuffix;
@property (nonatomic, copy, readonly) NSString *instName;
@property (nonatomic, copy) NSString *webUrl;
@property (nonatomic, readonly) enum UnifyWebViewAppType moduleType;
@property (nonatomic, readonly) BOOL checkJSMessageEnabled;
@property (nonatomic, readonly) BOOL fullScreenEnabled;
@property (nonatomic, readonly) ZMUnifyWebViewConfiguration *getWebViewConfiguration;

- (BOOL)startLoadingHomeUrl;
- (BOOL)startLoadingUrl:(NSString *)url;
- (BOOL)startLoadingUrl:(NSString *)url isNavigateAction:(BOOL)isNavigateAction;
- (BOOL)doLoadURLAction:(NSString *)url isNavigateAction:(BOOL)isNavigateAction;
- (void)webviewReload:(NSString *)url;

- (void)viewDidLoad;
- (BOOL)loadWebView;
- (void)webViewDidLoad;
- (NSDictionary *)getParams:(WKScriptMessage *)message;
- (void)webviewWillRelease;
- (void)webViewDidFinishNavigation;
- (nullable NSDictionary *)headerDict;
- (BOOL)forceKillWebContentProcessOnDestroyEnabled;
- (BOOL)shouldIgnoreMessage:(WKScriptMessage *)message;
- (void)didReceiveCustomScriptMessage:(WKScriptMessage *)message;
- (void)reloadHomePage;
- (void)releaseWebView;
- (WKWebsiteDataStore *)websiteDataStoreWithConfiguration:(ZMUnifyWebViewConfiguration *)configuration;
- (ZMUnifyWebViewService *)shareUnifyWebViewService;
- (ZMUnifyWebDataStoreHelper *)dataStoreHelper;

@end

NS_ASSUME_NONNULL_END

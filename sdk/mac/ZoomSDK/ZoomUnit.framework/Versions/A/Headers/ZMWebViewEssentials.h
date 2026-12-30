//
//  ZMWebViewEssentials.h
//  ZoomUnit
//
//  Created by Lester Gong on 2023/5/22.
//  Copyright © 2021 us.zoom. All rights reserved.
//

#import <ZoomUnit/zoom_client_conf.h>
#import <Prism/Prism.h>
#import <ZoomUnit/ZPBundleHelper.h>
#import <ZoomUnit/ZMProductBuildMgr.h>
#import <ZoomUnit/ZMAppProtocol.h>
#import <ZoomUnit/ZMPkgAuthHelper.h>
#import <ZoomUnit/ZMMessagePort.h>
#import <ZoomUnit/ZPLogHelper.h>
#import <ZoomUnit/NSView+ZoomUnit.h>
#import <ZoomUnit/NSBundle+ZoomUnit.h>
#import <WebKit/WebKit.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMWebViewEssentials : NSObject

//The unified response to runOpenPanelWithParameters
+ (void)webView:(WKWebView *)webView
     parameters:(WKOpenPanelParameters *)parameters
          frame:(WKFrameInfo *)frame
        handler:(void (^)(NSArray<NSURL *> *URLs))completionHandler;

+ (NSInteger)extractErrorCodeFromTraitedURL:(NSString*)urlString
                           defaultErrorCode:(NSInteger)defaultErrorCode;
+ (NSString*)ZMMTLanguageCookie;
+ (NSString*)extractHost:(NSString*)protocalDomain;
@end

@interface ZMWebLoadingView : ZMBaseView
- (instancetype)initWithTitle:(NSString*)title;
@end

NS_ASSUME_NONNULL_END

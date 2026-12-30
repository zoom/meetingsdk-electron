//
//  ZMUpgradeIntroViewController.h
//  ChatUI
//
//  Created by Huxley Yang on 2/2/23.
//  Copyright © 2023 Zoom. All rights reserved.
//

#import <Cocoa/Cocoa.h>
#import <PTUIBridge/IZMUpgradeMgr.h>
#import <zChatComponent/ZMWebErrorView.h>

@class ZMPlainWindow;
@protocol ZMUnifyWebViewProtocol;

NS_ASSUME_NONNULL_BEGIN

#define kZMUpgradeUIFromMarketingBanner @"marketingbanner"
#define kZMUpgradeUIFromInMeetingDialog @"inmeetingdialog"
#define kZMUpgradeUIFromPostMeetingDialog @"postmeetingdialog"

@interface ZMUpgradeIntroViewController : NSViewController

@property (weak, readonly) NSWindow *hostWindow;
@property (strong, nonatomic, nullable) ZMPlainWindow *window;
@property (strong, nonatomic, nullable) id<ZMUnifyWebViewProtocol> unifyWebView;
@property (strong, nonatomic, nullable) ZMWebErrorView *errorView;
@property (assign, nonatomic) BOOL needDelayCloseWebview;
@property (strong, nonatomic, nullable) NSTimer *timer;
@property (assign, nonatomic) ZMUpgradeUISource source;

- (void)showOnHostWindow:(NSWindow *)hostWindow;
- (void)showOnHostWindow:(NSWindow *)hostWindow kvsExtra:(NSDictionary *)kvsExtra;
+ (BOOL)isUpgradeSettingOpenDialog;
- (void)eventTrackingFrom:(ZMUpgradeUISource)from showing:(BOOL)showing;
- (void)eventTrackingFrom:(ZMUpgradeUISource)from showing:(BOOL)showing message:(NSString*) msg;
+ (NSString * _Nullable)zoomDomain;
- (void)onUpgradeNow:(NSString *)url;
- (void)onViewAll:(NSString *)url;
+ (NSHTTPCookie *)cookieContainSessionIDWithRequest:(NSURLRequest *)urlRequest;
- (void)applySessionCookieForRequest:(NSURLRequest *)urlRequest;
- (void)closeWebView;

@end

NS_ASSUME_NONNULL_END

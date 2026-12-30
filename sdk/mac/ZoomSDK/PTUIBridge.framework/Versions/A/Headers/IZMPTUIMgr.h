//
//  IZMPTUIMgr.h
//  PTUIBridge
//
//  Created by fistice on 2024/10/23.
//

#ifndef IZMPTUIMgr_h
#define IZMPTUIMgr_h

#import <Foundation/Foundation.h>
#import <PTUIBridge/ZMPTRouterCenter.h>

@class PZMToastCoordinator;
@class NSWindow;

@protocol IZMPTUIMgr <NSObject>

- (NSWindow *)responsibleWindow;
- (PZMToastCoordinator *)toastCoordinator;
- (void)showFeedbackWindow;
- (BOOL)isChatUILoaded;
@end
//ZMSharedFor(IZMPTUIMgr)

/// Posted when a navigation started by an open_alert deeplink finishes in the webview modal, whether
/// it loaded or failed. Passed as the notificationNameOnWebviewFinish argument below by whoever
/// routes the deeplink, and observed by the merchandising banner, which is the only producer of
/// open_alert links. Defined in ZMPTUIBridgeDefinition.m, next to the other PTUIBridge constants.
extern NSNotificationName const ZMOpenAlertWebViewFinishNotification;

/// Keys in the navigation-finish notification's userInfo. The URL is the requested URL.
FOUNDATION_EXPORT NSString * const ZMPTWebViewModalFinishNotificationURLKey;
FOUNDATION_EXPORT NSString * const ZMPTWebViewModalFinishNotificationErrorCodeKey;
FOUNDATION_EXPORT NSString * const ZMPTWebViewModalFinishNotificationHTTPStatusKey;
/// Absent when externalInformation is nil or empty.
FOUNDATION_EXPORT NSString * const ZMPTWebViewModalFinishNotificationExternalInformationKey;

#endif /* IZMPTUIMgr_h */

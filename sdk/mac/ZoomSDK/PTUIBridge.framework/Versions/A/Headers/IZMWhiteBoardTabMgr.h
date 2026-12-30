//
//  IZMWhiteBoardTabMgr.h
//  PTUIBridge
//
//  Created by Lester Gong on 2026/10/30.
//

#ifndef IZMWhiteBoardTabMgr_h
#define IZMWhiteBoardTabMgr_h

#import <Cocoa/Cocoa.h>
#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/IZMMainTabsData.h>

NS_ASSUME_NONNULL_BEGIN

#ifdef __cplusplus
class IWBWebViewJSMessageSender;
#endif

@protocol IZMWhiteBoardTabMgr <ZMPTRoutableObject, ZMBaseTabsDataProtocol>

@property (copy, readonly) NSString * _Nullable domain;
@property (copy, readonly) NSString * _Nullable clusterName;
@property (copy, readonly) NSString * _Nullable zak;
@property (nonatomic, assign) BOOL visible;

- (void)onZRDetectPairStatusChanged;
- (void)queryCanvas:(BOOL * _Nullable)isInCanvas
              docId:(NSString *_Nullable *_Nullable)docId
            docName:(NSString *_Nullable *_Nullable)docName;

- (void)navigate2Dashboard;
- (void)navigate2Canvas:(NSString * _Nullable)canvasUrlString;

- (void)aPoppedWindowWillClose:(NSWindowController * _Nullable)aPoppedWindow;
- (void)refreshAllDashboards;

- (BOOL)activateTabAndOpenShareLink:(NSString * _Nullable)shareLinkURL;
- (BOOL)activateTabAndOpenDoc:(NSString * _Nullable)docId;
- (BOOL)activateTabAndNavigate2Dashboard;
- (BOOL)activateTabAndOpenURL:(NSString * _Nullable)stringURL;

- (BOOL)openDocInPoppedWindow:(NSString * _Nullable)urlString;
#ifdef __cplusplus
- (void)closeMatchedWindow:(IWBWebViewJSMessageSender * _Nullable)jsMessagePointer;
#else
- (void)closeMatchedWindow:(void * _Nullable)jsMessagePointer;
#endif
- (void)updateFeatureEnable:(BOOL)isEnabled;

@property (strong, readonly, nonnull) ZMTabItemMgr * asZMTabItemMgr;
@end

NS_ASSUME_NONNULL_END

#ifndef ZMSharedWhiteBoardTabMgr
#define ZMSharedWhiteBoardTabMgr ZMPTSharedFor(IZMWhiteBoardTabMgr)
#endif /* ZMSharedWhiteBoardTabMgr */

#endif

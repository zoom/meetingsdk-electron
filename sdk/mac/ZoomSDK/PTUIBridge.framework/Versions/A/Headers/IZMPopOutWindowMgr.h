//
//  IZMPopOutWindowMgr.h
//  PTUIBridge
//
//  Created by Devl on 10/30/2026.
//  Copyright © 2026 Zoom. All rights reserved.
//

#import <AppKit/AppKit.h>
#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/ZMTabDefineHeader.h>
#import <PTUIBridge/ZMPopOutWindowContext.h>
#import <PTUIBridge/ZMPopOutWindowMgrDefine.h>

NS_ASSUME_NONNULL_BEGIN

@class PZMToastCoordinator;

@protocol IZMPopOutWindow <NSObject>

@property (nonatomic, readonly) ZMMainTabsType tabType;
@property (nonatomic, copy, readonly) NSString *zmIdentifier;
@property (nonatomic, readonly) PZMToastCoordinator *toastCoordinator;

- (void)setDefaultPopOutOriginWithOffset:(NSPoint)offset;
- (void)moveToDraggingScreenPoint:(NSPoint)screenPoint offsetX:(CGFloat)offsetX;

@end

/**
 * @router ZMPTShared
 */
@protocol IZMPopOutWindowMgr <ZMPTRoutableObject>

- (void)cleanUp;

// Pop Out
- (BOOL)popOutView:(NSView *)view forContext:(ZMPopOutWindowContext *)context;
- (BOOL)popOutURL:(NSString *)url forTabType:(ZMMainTabsType)tabType webViewOptions:(ZMPopOutWebViewOptions *)options;

// Window Lookup
- (nullable NSWindow<IZMPopOutWindow> *)windowForTabType:(ZMMainTabsType)tabType identifier:(NSString *)identifier;
- (BOOL)isPoppedOutForTabType:(ZMMainTabsType)tabType;
- (BOOL)isPoppedOutForTabType:(ZMMainTabsType)tabType identifier:(NSString *)identifier;

// Window Actions
- (void)bringWindowsToFrontForTabType:(ZMMainTabsType)tabType;
- (void)bringWindowToFrontForTabType:(ZMMainTabsType)tabType identifier:(NSString *)identifier;

// Merge Back
- (void)mergeBackForTabType:(ZMMainTabsType)tabType identifier:(NSString *)identifier;

// Configuration
- (void)setMaxPopOutCount:(NSInteger)maxCount forTabType:(ZMMainTabsType)tabType;

// Web View
- (nullable NSString *)webViewIDForURL:(NSString *)url;

@end

NS_ASSUME_NONNULL_END

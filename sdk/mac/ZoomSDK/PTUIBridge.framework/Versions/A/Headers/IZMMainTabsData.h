//
//  IZMMainTabsData.h
//  zChatUI
//
//  Created by Kay Fu on 10/25/24.
//  Copyright © 2024 Zoom. All rights reserved.
//

#import <PTUIBridge/IZMMainTabsLifeCycle.h>
#import <PTUIBridge/ZMPTTabNavigationProtocol.h>
#import <PTUIBridge/ZMTabDefineHeader.h>

NS_ASSUME_NONNULL_BEGIN
 
@protocol ZMBaseTabsDataProtocol <NSObject, IZMMainTabsLifeCycle>

@required
@property (nonatomic, assign, readonly) BOOL isZapp;
@property (nonatomic, assign, readonly) BOOL isIconReady;

@property (nonatomic, assign, readonly) BOOL isSupportReload;
@property (nonatomic, assign, readonly) BOOL isSupportPopout;

@property (nonatomic, assign, readonly) BOOL isFeatureEnable;
@property (nonatomic, assign, readonly) CGFloat priority;
@property (nonatomic, strong, readonly) NSView *displayView;
@property (nonatomic, copy, readonly) NSString *zmIdentifier;

@property (nonatomic, copy, readonly) NSString *webviewID;
@property (nonatomic, copy, readonly) NSString *tabName;
@property (nonatomic, strong, readonly, nullable) NSImage *tabIcon;

- (void)reloadTab;

- (void)windowWillCompress:(NSWindow *)window;
- (void)windowDidCompress:(NSWindow *)window;
- (void)windowWillDecompress:(NSWindow *)window;
- (void)windowDidDecompress:(NSWindow *)window;

@optional
/// Lazily kicks off this tab's icon download when it first becomes visible. Once-guarded.
- (void)triggerIconDownloadIfNeeded;

@end

NS_ASSUME_NONNULL_END

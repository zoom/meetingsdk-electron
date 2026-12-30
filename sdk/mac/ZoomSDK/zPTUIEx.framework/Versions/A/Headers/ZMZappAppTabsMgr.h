//
//  ZMZappAppTabsMgr.h
//  zChatUI
//
//  Created by Codex on 2026/4/13.
//

#import <ZoomUnit/IZMZappAppTabs.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMZappAppTabsModuleObserver;

@interface ZMZappAppTabsMgr : NSObject <IZMZappAppTabs, ZMZappAppTabsModuleObserver>

- (BOOL)isPTAppTabsModeEnabled;
- (void)onPTAppTabsModeChanged;
- (void)onClickPTAppTab:(NSString *)appId;
- (void)onAppTabPopOut:(NSString *)appId isPopout:(BOOL)isPopout;
- (NSArray<NSString *> *)webViewGuidsForAppTabMovedToMore:(NSString *)appId;
- (nullable NSString *)tabIdForAppId:(nullable NSString *)appId;
- (nullable NSString *)appIdForTabId:(nullable NSString *)tabId;

@end

NS_ASSUME_NONNULL_END

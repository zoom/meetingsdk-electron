//
//  ZMZappInstanceEventsProtocol.h
//  ZoomUnit
//
//  Copyright © 2026 Zoom. All rights reserved.
//

#ifndef ZMZappInstanceEventsProtocol_h
#define ZMZappInstanceEventsProtocol_h

#import <Foundation/Foundation.h>
#import <ZoomUnit/ZPZAppAdapter.h>

#ifdef __cplusplus
namespace zoom_apps {
enum class AutoOpenSettingType : int;
}
#endif

typedef NS_ENUM(NSInteger, ZMMeetingHybridAppUIAction) {
    ZMMeetingHybridAppUIActionPopout,
    ZMMeetingHybridAppUIActionDock,
    ZMMeetingHybridAppUIActionClose,
};

@protocol ZMZappInstanceEventsProtocol <NSObject>
@optional

// Dedicated meeting panels may own a hybrid app outside the Zoom Apps browser.
// Only the owner of BOTH identifiers may set handled and success.
- (void)onMeetingHybridAppUIAction:(ZMMeetingHybridAppUIAction)action
                            appId:(NSString *)appId
                        webviewId:(NSString *)webviewId
                             size:(NSSize)size
                          handled:(BOOL *)handled
                          success:(BOOL *)success;

- (void)onCloseButtonClicked:(ZMAppType)appType;
- (void)onExpandButtonClicked:(ZMAppType)appType isExpand:(BOOL)expand;
- (void)onNotifyAppModuleWillBeDestroyed;
- (void)onGetViewExpandStatus:(ZMAppType)appType isExpand:(BOOL *)expand;
- (void)onNotifyApp:(ZMAppType)appType openedCount:(NSInteger)count;
- (void)updateZoomAppsWithDatas:(NSArray<ZPZAppHeader *> *)datas;
#ifdef __cplusplus
- (void)updateZoomAppsWithAutoOpenType:(zoom_apps::AutoOpenSettingType)showType forAppId:(NSString *)appId;
#endif
- (void)keepAppsLimitTipIfNeeded;
- (void)autoOpenManageBtnClick;
- (void)openAutoOpenSettings;
- (void)updateCookieClearDate:(NSString *)dateStr;
- (void)openAppSettingMenu;
- (void)markInstallAppsDataFromCallback;

@end

#endif /* ZMZappInstanceEventsProtocol_h */

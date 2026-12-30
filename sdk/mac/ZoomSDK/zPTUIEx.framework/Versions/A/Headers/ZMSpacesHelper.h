//
//  ZMSpacesHelper.h
//  ChatUI
//
//  Created by Nicho Li on 2023/7/11.
//  Copyright © 2023 Zoom. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <PTUIBridge/ZMViewMgr.h>
#import <PTUIBridge/IZMSpacesTab.h>

#ifdef ENABLE_ZOOM_SPACES

@interface ZMSpacesHelper : NSObject

@property (nonatomic, strong) ZMTabItemMgr<IZMSpacesTab> *spacesTabMgr;

- (void)cleanUp;

- (void)onZoomLoginFinished;
- (void)onZoomLogoutFinished;

- (void)onMainTabsChanged;
- (void)onSpacesTabOptionsChanged;
- (void)onSpacesSettingsChanged:(NSUInteger)changedSettings;

- (void)showSpacesTab;

@end

#endif



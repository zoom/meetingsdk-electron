//
//  ZMCalendarMgr.h
//  SaasBeePTUIModule
//
//  Created by Dongbiao on 10/29/20.
//  Copyright © 2020 Zoom. All rights reserved.
//

#import <Cocoa/Cocoa.h>

#import <PTUIBridge/ZMViewMgr.h>
#import <PTUIBridge/IZMCalendarTab.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMCalendarTabMgr : ZMTabItemMgr <IZMCalendarTab>
- (void)updateFeatureEnable:(BOOL)isEnable;

@end

NS_ASSUME_NONNULL_END

//
//  CCITabMgr.h
//  SaasBeePTUIModule
//
//  Created by Dongbiao on 10/29/20.
//  Copyright © 2020 Zoom. All rights reserved.
//

#import <Cocoa/Cocoa.h>

#import <PTUIBridge/ZMViewMgr.h>
#import <PTUIBridge/IZMCCITab.h>

NS_ASSUME_NONNULL_BEGIN

@interface CCITabMgr : ZMTabItemMgr <IZMCCITab>

@end

NS_ASSUME_NONNULL_END

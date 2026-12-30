//
//  ZMSchedulerTabMgr.h
//  zPTUIEx
//
//  Created by benn on 10/31/23.
//  Copyright © 2023 Zoom. All rights reserved.
//

#import <Cocoa/Cocoa.h>

#import <PTUIBridge/ZMViewMgr.h>
#import <PTUIBridge/IZMSchedulerTab.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMSchedulerTabMgr : ZMTabItemMgr <IZMSchedulerTab>

- (void)updateSchedulerTab;
- (void)navigationToURL:(NSString *)url;
@end

NS_ASSUME_NONNULL_END

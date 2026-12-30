//
//  ZMZappMgr.h
//  zChatUI
//
//  Created by Peter Xu on 9/15/20.
//  Copyright © 2020 Zoom. All rights reserved.
//

#import <PTUIBridge/ZMViewMgr.h>
#import <PTUIBridge/IZMZappTab.h>

@interface ZMZappMgr : ZMTabItemMgr <IZMZappTab>
- (BOOL)isViewVisible;
- (void)updateTabVisible:(BOOL)visible;
- (BOOL)isViewPopOut;
- (void)bringAppWindowToFront;
@end


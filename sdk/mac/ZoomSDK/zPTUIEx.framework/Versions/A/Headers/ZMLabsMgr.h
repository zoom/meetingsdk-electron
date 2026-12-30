//
//  ZMLabsMgr.h
//  ChatUI
//
//  Created by Totti Zheng on 11/6/22.
//  Copyright © 2022 Zoom. All rights reserved.
//

#import <PTUIBridge/ZMViewMgr.h>
#import <PTUIBridge/IZMLabsTab.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMLabsMgr : ZMTabItemMgr <IZMLabsTab>

- (BOOL)isViewVisible;
- (BOOL)isViewPopOut;

@end

NS_ASSUME_NONNULL_END

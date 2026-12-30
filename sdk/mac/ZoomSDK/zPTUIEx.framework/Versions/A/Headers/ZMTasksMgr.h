//
//  ZMTasksMgr.h
//  ChatUI
//
//  Created by Lester Gong on 2023/10/7.
//  Copyright © 2023 Zoom. All rights reserved.
//

#import <zPTUIEx/ZMEmbeddedTabItemMgr.h>
#import <PTUIBridge/IZMTasksTab.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMTasksMgr : ZMEmbeddedTabItemMgr <IZMTasksTab>

@property (nonatomic, assign, readonly, class) BOOL isEnabled;

- (void)onToast:(id)toast;

@end

NS_ASSUME_NONNULL_END

//
//  ZMSipFaxMgr.h
//  zPTUIEx
//
//  Created by lisa.si on 2023/10/17.
//  Copyright © 2023 Zoom. All rights reserved.
//

#import <PTUIBridge/ZMViewMgr.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMSipFaxMgr : ZMTabItemMgr
- (void)onSipUserStatusChange:(NSInteger)status;
- (int)getFaxUnreadCount;
- (void)onFaxUnreadCountChanged:(int)count;
- (BOOL)isCurrentInFaxTab;

@end

NS_ASSUME_NONNULL_END

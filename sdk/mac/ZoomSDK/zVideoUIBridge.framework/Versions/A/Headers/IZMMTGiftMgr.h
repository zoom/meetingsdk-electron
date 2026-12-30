//
//  IZMMTGiftMgr.h
//  VideoUI
//
//  Created by Devl on 6/10/25.
//  Copyright © 2025 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMMTGiftMgr <NSObject>

- (void)closeGiftPanel;

- (void)showFirstTimeGiftPanel;
- (void)showPayRemindGiftPanel;

@end

NS_ASSUME_NONNULL_END

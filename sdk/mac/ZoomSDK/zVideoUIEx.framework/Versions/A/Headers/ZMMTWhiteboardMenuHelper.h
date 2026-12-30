//
//  ZMMTWhiteboardMenuHelper.h
//  zVideoUIEx
//
//  Created by Yutong.Xiu on 2024/1/31.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMenu;
@class ZMMTWhiteboardViewController;

@interface ZMMTWhiteboardMenuHelper : NSObject

@property (nonatomic, weak) ZMMTWhiteboardViewController *whiteboardViewController;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithViewController:(ZMMTWhiteboardViewController *)controller;

- (BOOL)canShowMenu;
- (ZMMenu *)getMoreMenu;

@end

NS_ASSUME_NONNULL_END

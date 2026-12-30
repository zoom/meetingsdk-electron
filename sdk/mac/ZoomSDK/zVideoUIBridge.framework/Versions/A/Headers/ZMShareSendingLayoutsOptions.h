//
//  ZMShareLayoutsOptions.h
//  VideoUI
//
//  Created by walt.li on 8/24/23.
//  Copyright © 2023 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMShareZoomWindowsOptions;

@interface ZMShareSendingOptions : NSObject
@property (nonatomic, assign) BOOL videoShare;
@property (nonatomic, assign) BOOL audioShare;
@property (nonatomic, assign) BOOL boShare;
@property (nonatomic, assign) BOOL privateShare;
@property (nonatomic, assign) BOOL fullHD;
@property (nonatomic, assign) BOOL highFPS;
@property (nonatomic, assign) BOOL videoShare4K;
@property (nonatomic, strong, nullable) ZMShareZoomWindowsOptions *shareZoomWindowsOptions;
@property (nonatomic, assign) BOOL showWatermark;
@end

typedef NS_ENUM(NSUInteger, ZMShareSendingLayoutsItemType) {
    ZMShareSendingLayoutsItemType_Share,
    ZMShareSendingLayoutsItemType_Video,
    ZMShareSendingLayoutsItemType_Wallpaper,
};

@interface ZMShareSendingLayoutsItem : NSObject
@property (nonatomic, assign) ZMShareSendingLayoutsItemType type;
@property (nonatomic, assign) NSRect rectRatio;
@property (nonatomic, assign) NSUInteger zIndex;
@property (nonatomic, retain) ZMUser *user;
@property (nonatomic, assign) BOOL bkTransparent;
@property (nonatomic, retain) NSString *wallpaperId;
@property (nonatomic, retain) NSImage *wallpaper;

+ (instancetype)shareLayoutsItem;
+ (instancetype)videoLayoutsItem;
+ (instancetype)wallpaperLayoutsItem;
+ (NSRect)fullrectRatio;
@end

@interface ZMShareSendingLayouts : NSObject
+ (instancetype)defaultLayouts;
@property (nonatomic, retain) NSArray<ZMShareSendingLayoutsItem *> *items;
@property (nonatomic, assign) CGFloat whRatio;

@end

NS_ASSUME_NONNULL_END

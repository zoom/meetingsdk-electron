//
//  ZMConfSharingViewControllerDef.h
//  VideoUI
//
//  Created by walt.li on 7/18/23.
//  Copyright © 2023 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/IZMMTSharingViewController.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTVideoMask;
@interface ZMConfSharingLayoutItem : NSObject

@property (assign) ZMConfSharingLayoutItemType type;
@property (assign) NSRect ratioRect;
#ifdef __cplusplus
@property (retain, nullable) ZMUser *user;//for video
#endif
@property (copy) NSString *wallpaperId;// for wallpaper
@property (assign) BOOL shouldExcludeBackground;// for video
@property (assign) BOOL hidden;
@end

@interface ZMConfSharingLayout : NSObject
@property (nonatomic, retain) NSArray<ZMConfSharingLayoutItem *> *items;
@property (nonatomic, assign) BOOL isDefaultLayout;
@property (nonatomic, assign) CGFloat widthHeightRatio;
@end

NS_ASSUME_NONNULL_END

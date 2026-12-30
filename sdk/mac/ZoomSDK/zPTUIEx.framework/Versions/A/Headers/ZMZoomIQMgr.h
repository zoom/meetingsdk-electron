//
//  ZMZoomIQMgr.h
//  zPTUIEx
//
//  Created by Slevin Zhang on 2022/8/23.
//  Copyright © 2022 Zoom. All rights reserved.
//

#import <PTUIBridge/ZMViewMgr.h>
#import <PTUIBridge/IZMZoomIQTab.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMZoomIQMgr : ZMTabItemMgr <IZMZoomIQTab>

- (void)loadCustomPage:(NSString *)url;

@end

NS_ASSUME_NONNULL_END

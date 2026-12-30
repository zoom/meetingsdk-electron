//
//  IZMMTTabBarService.h
//  VideoUIBridge
//
//  Created by Yutong.Xiu on 2024/2/24.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#ifndef IZMMTTabBarService_h
#define IZMMTTabBarService_h

#import <zVideoUIBridge/ZMMTViewType.h>

@class ZMMTTabBarLogCenter;
@class ZMShareSource;
@protocol IZMMTTabBarMgr;

/**
 * @router ZMMTShared
 */
@protocol IZMMTTabBarService <ZMRoutableObject>

- (id<IZMMTTabBarMgr>)tabBarMgrForViewType:(ZMMTType)type;
- (BOOL)canShowVideoPanelMenuItemForViewType:(ZMMTType)type;
- (ZMMTTabBarLogCenter *)logCenter;

- (void)reloadData;
- (BOOL)isWhiteboardPoppedOut;
- (void)destroyAllRenders;
- (void)setNeedsReload:(BOOL)needsReload;
- (void)closeMenuForShareSource:(ZMShareSource *)source;

@end

#endif /* IZMMTTabBarService_h */

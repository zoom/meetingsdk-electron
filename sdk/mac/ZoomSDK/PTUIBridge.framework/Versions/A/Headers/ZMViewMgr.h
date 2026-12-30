//
//  ZMViewMgr.h
//  zChatUI
//
//  Created by Huxley Yang on 2018/1/22.
//  Copyright © 2018 Zipow. All rights reserved.
//

#import <PTUIBridge/ZMTabDefineHeader.h>
#import <PTUIBridge/IZMMainTabsData.h>
#import <PTUIBridge/IZMMainTabsLifeCycle.h>
#import <PTUIBridge/ZMPopOutWindowMgrDefine.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMViewMgr : ZMBaseViewController <ZMObjectDispose, ZMPTTabNavigationProtocol, ZMBaseTabsDataProtocol, IZMMainTabsLifeCycle>
@property (nonatomic) BOOL visible;//default is YES
@end

@class ZMMainTabsMgr;
@class ZMTabItem;

@interface ZMTabItemMgr : ZMViewMgr <ZMPopOutWindowMgrProtocol>
//TODO: remove ZMMainTabsMgr define @kay.fu
@property (readonly) ZMMainTabsMgr *mainTabsMgr;
@property (readonly) ZMTabItem *tabItem;

@property (nonatomic,assign) ZMMainTabsType type;

@end

NS_ASSUME_NONNULL_END

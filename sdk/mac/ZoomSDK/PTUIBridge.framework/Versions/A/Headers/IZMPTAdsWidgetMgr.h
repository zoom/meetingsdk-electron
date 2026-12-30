//
//  IZMPTAdsWidgetMgr.h
//  PTUIEx
//
//  Created by Lester Gong on 2026/11/24
//

#ifndef IZMPTAdsWidgetMgr_h
#define IZMPTAdsWidgetMgr_h

#import <Cocoa/Cocoa.h>
#import <PTUIBridge/ZMPTRouterCenter.h>
struct CmmAdsWidgetItem_s;
typedef struct CmmAdsWidgetItem_s CmmAdsWidgetItem;

NS_ASSUME_NONNULL_BEGIN

@protocol IZMPTAdsWidgetMgr <ZMPTRoutableObject>

- (void)setAdsWidgetContainerProvider:(nullable NSView * _Nullable (^)(void))containerProvider
                            didUpdate:(nullable void (^)(NSView * _Nullable view, CGFloat height))didUpdate;

- (void)onZpnsAdsWidgetReceived:(const CmmAdsWidgetItem&)ads_widget_item;

@end

NS_ASSUME_NONNULL_END

#ifndef ZMSharedAdsWidgetMgr
#define ZMSharedAdsWidgetMgr ZMPTSharedFor(IZMPTAdsWidgetMgr)
#endif /* ZMSharedAdsWidgetMgr */

#endif

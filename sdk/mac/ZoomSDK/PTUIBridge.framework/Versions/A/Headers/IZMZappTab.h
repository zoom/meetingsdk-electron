#ifndef IZMZappTab_h
#define IZMZappTab_h

#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/IZMMainTabsData.h>

@class ZMTabItem;

@protocol IZMZappTab <ZMPTRoutableObject, ZMBaseTabsDataProtocol>

@property (nonatomic, strong, readonly) ZMTabItem *tabItem;

@end

#endif

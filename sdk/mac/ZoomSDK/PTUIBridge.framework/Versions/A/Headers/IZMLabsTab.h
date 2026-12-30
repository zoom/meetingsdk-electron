#ifndef IZMLabsTab_h
#define IZMLabsTab_h

#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/IZMMainTabsData.h>

@protocol IZMLabsTab <ZMPTRoutableObject, ZMBaseTabsDataProtocol>

- (BOOL)isViewVisible;
- (BOOL)isViewPopOut;

@end

#endif

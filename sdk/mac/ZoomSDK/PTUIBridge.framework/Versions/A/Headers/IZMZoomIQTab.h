#ifndef IZMZoomIQTab_h
#define IZMZoomIQTab_h

#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/IZMMainTabsData.h>

@protocol IZMZoomIQTab <ZMPTRoutableObject, ZMBaseTabsDataProtocol>

- (void)loadCustomPage:(NSString *)url;

@end

#endif

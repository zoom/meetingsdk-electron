#ifndef IZMSchedulerTab_h
#define IZMSchedulerTab_h

#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/IZMMainTabsData.h>

@protocol IZMSchedulerTab <ZMPTRoutableObject, ZMBaseTabsDataProtocol>

- (void)navigationToURL:(NSString *)url;

@end

#endif

#ifndef IZMWorkFlowTab_h
#define IZMWorkFlowTab_h

#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/IZMMainTabsData.h>

@protocol IZMWorkFlowTab <ZMPTRoutableObject, ZMBaseTabsDataProtocol>

- (void)navigationToURL:(NSString *)url;

@end

#endif

#ifndef IZMSurveysTab_h
#define IZMSurveysTab_h

#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/IZMMainTabsData.h>

@protocol IZMSurveysTab <ZMPTRoutableObject, ZMBaseTabsDataProtocol>

@property (nonatomic, assign) BOOL visible;

@end

#endif

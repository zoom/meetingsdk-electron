#ifndef IZMCalendarTab_h
#define IZMCalendarTab_h

#import <PTUIBridge/ZMPTRouterCenter.h>
#import <PTUIBridge/IZMMainTabsData.h>

FOUNDATION_EXPORT NSString *kIMShowCalendarRequest;

@protocol IZMCalendarTab <ZMPTRoutableObject, ZMBaseTabsDataProtocol>

@property (nonatomic, assign) BOOL visible;

- (void)updateFeatureEnable:(BOOL)isEnable;

@end

#endif

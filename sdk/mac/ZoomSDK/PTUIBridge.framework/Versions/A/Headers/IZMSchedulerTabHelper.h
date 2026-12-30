#ifndef IZMSchedulerTabHelper_h
#define IZMSchedulerTabHelper_h

#import <Prism/ZMRoutableObject.h>

/** @router ZMShared */
@protocol IZMSchedulerTabHelper <ZMRoutableObject>

- (void)schedulerTabViewDidAppear;
- (BOOL)isZoomBookingFeatureEnabled;
- (BOOL)isZoomSchedulerFreeTrialEligible;
- (void)reloadBookingTab;
- (void)navigateBooking:(NSString *)url;

@end

#endif

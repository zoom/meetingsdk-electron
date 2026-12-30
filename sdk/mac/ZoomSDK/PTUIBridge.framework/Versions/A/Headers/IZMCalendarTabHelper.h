#ifndef IZMCalendarTabHelper_h
#define IZMCalendarTabHelper_h

#import <Prism/ZMRoutableObject.h>

/** @router ZMShared */
@protocol IZMCalendarTabHelper <ZMRoutableObject>

- (BOOL)isCalendarTabNewMeetingListEnabled;
- (BOOL)isCalendarTabConfiguredWithGoogleOrO365;
- (BOOL)isCalendarTabFeatureEnabled;
- (BOOL)isCalendarTabLoaded;
- (void)reloadCalendarTab;
- (void)setCalendarTabPopoutState:(BOOL)popout;

@end

#endif

#ifndef IZMMTRecordingLayoutAdapter_h
#define IZMMTRecordingLayoutAdapter_h

#import <zVideoUIBridge/ZMMTVideoViewController.h>

@class ZMConfSharingRecordingInfo, ZMConfSession;
@protocol IZMMTDynamicViewController, IZMMTCustomViewController;
@protocol IZMMTSharingViewController, IZMMTWhiteboardViewController, IZMMTDocViewController;

/**
 * @router ZMMTShared
 */
@protocol IZMMTRecordingLayoutAdapter <ZMRoutableObject>
@property (nonatomic, readonly) ZMMTContentType mainContentType;
- (BOOL)isShareZoomWindowsEnabledForSession:(ZMConfSession *)session;
- (NSView *)recordingCoordinateView;
- (ZMMTVideoViewController<IZMMTDynamicViewController> *)dynamicViewController;
- (ZMMTVideoViewController<IZMMTCustomViewController> *)customViewController;
- (ZMMTVideoViewController *)simuliveViewController;
- (id<IZMMTSharingViewController>)sharingViewController;
- (ZMMTBaseViewController<IZMMTWhiteboardViewController> *)whiteboardViewController;
- (ZMMTBaseViewController<IZMMTDocViewController> *)docViewController;
- (NSArray *)thumbnailVideoViewsForRecording;
- (NSImage *)defaultRecordingAvatar;
- (void)prepareSendingShareForRecording:(BOOL)force;
- (void)updateFitRecordingIndicator;
- (void)updateParticipantRecordingStatus;
- (void)updateRecordingDisclaimerWording;
- (void)showRecordingDisclaimer;
@end

#endif /* IZMMTRecordingLayoutAdapter_h */

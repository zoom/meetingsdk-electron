//
//  ZMMTConstants.h
//  zVideoUI
//
//  Created by francis zhuo on 5/19/20.
//  Copyright © 2020 zoom.us. All rights reserved.
//

#ifndef ZMMTConstants_h
#define ZMMTConstants_h

#import <stdint.h>
#import <ZoomUnit/ZoomUnit.h>

NS_ASSUME_NONNULL_BEGIN
FOUNDATION_EXPORT NSString *const ZMMTMyNotesCoachmarkEntry;

@class ZMShareSource;

@protocol ZMMTTrackingViewDelegate <NSObject>
@optional
- (void)onMouseEntered:(nonnull NSView *)view;
- (void)onMouseMoved:(nonnull NSView *)view;
- (void)onMouseExited:(nonnull NSView *)view;
@end
NS_ASSUME_NONNULL_END

#import <zVideoUIBridge/ZMUIConstants.h>
NS_ASSUME_NONNULL_BEGIN
@class ZMUser;
@class ZMConfSession;

@protocol ZMMTMeetingLifeProtocol<NSObject>
@optional
- (void)onMeetingConnecting:(ZMConfSession*)session;
- (void)onMeetingDidStart:(ZMConfSession*)session;
- (void)onMeetingDidFailed:(ZMConfSession*)session;
- (void)onMeetingWillLeave:(ZMConfSession*)session endReason:(uint32_t)endReason;
- (void)onMeetingDidLeave:(uint32_t)endReason;
@end

@protocol ZMMTForceUpdateProtocol<NSObject>
@optional
- (void)forceUpdateAllVideos:(ZMVideoUpdateStrategy)strategy;
- (void)forceUpdateVideo:(ZMVideoUpdateStrategy)strategy user:(ZMUser*)zmUser;

- (void)forceUpdateConference:(ZMConfUpdateStrategy)strategy user:(ZMUser*)zmUser;
- (void)forceUpdateConference:(ZMConfUpdateStrategy)strategy session:(ZMConfSession*)session;

@end
NS_ASSUME_NONNULL_END

static const ZMEventPriority ZMSessionLifeEventPriorityTransitionMgr = 0;
static const ZMEventPriority ZMSessionLifeEventPrioritySessionMgr = 1;
static NSString * _Nonnull const ZMMTPollObjCreatedNotification = @"ZMMTPollObjCreatedNotification";
static NSString * _Nonnull const ZMMTPollObjDestroyedNotification = @"ZMMTPollObjDestroyedNotification";

NS_ASSUME_NONNULL_BEGIN
@class ZMMTTransitionModel;
// Legacy UI/session lifecycle bus. Historically, many UI consumers treated
// SessionLife leave events as meeting-level leave events, so normal meeting
// leave still posts them for compatibility. New code that needs canonical
// meeting semantics or leave reason should prefer ZMMTMeetingLifeProtocol.
@protocol ZMMTSessionLifeProtocol<NSObject>
@optional
- (void)onSessionDidCreated:(ZMConfSession*)session;
- (void)onSessionDidFailed:(ZMConfSession*)session;
- (void)onSessionDidStart:(ZMConfSession*)session;
- (void)onSessionWillLeave:(ZMConfSession*)session;
- (void)onSessionDidLeave:(ZMConfSession*)session;

@optional
- (void)onSessionConfInstReady:(ZMConfSession*)session;
- (void)onSessionDidRebindConfInst:(ZMConfSession*)session;

@optional
- (void)onCurrentSessionChanged:(ZMConfSession*)session;
- (void)onCurrentSessionChanged:(ZMConfSession*)session detail:(ZMMTTransitionModel*)detail;
@end
NS_ASSUME_NONNULL_END

NS_ASSUME_NONNULL_BEGIN
/// Fired when ConfMgr rebuilds a per-MainConf manager for the current MainConf.
/// On a MainConf failover the bottom layer constructs a brand-new MainConf inst,
/// so its owned `IMultiConfFeatureManager` and legacy BO manager are reconstructed
/// and the previous instances are torn down. Any UI object that attached a sink to,
/// or cached a pointer/derived object from, `GetMultiConfFeatureManager()` /
/// `GetBOManager()` must re-acquire it here — the old instance is stale.
///
/// Timing: when these fire the new MainConf is already current, so the new managers
/// are already reachable through the ZMConfHelper getters and can be re-armed
/// synchronously. These also fire on the initial MainConf creation, so handlers
/// must be idempotent and tolerate the manager not being ready yet.
@protocol ZMMTConfMgrEventProtocol<NSObject>
@optional
- (void)onMultiConfFeatureMgrReset;
- (void)onOldBOMgrReset;
@end
NS_ASSUME_NONNULL_END

@protocol IZMMTRouterCenter <ZMRouterCenter>
@end
#define ZMMTRouterCenter (id<IZMMTRouterCenter>)[ZMRouterCenter.shared singletonForProtocol:@protocol(IZMMTRouterCenter)]
#define ZMMTSharedFor(P) ((id<P>)[ZMMTRouterCenter singletonForProtocol:@protocol(P)])
#define ZMMTEventPosterFor(P) ((id<P>)[ZMMTRouterCenter posterForProtocol:@protocol(P)])
#define ZMMTEventPosterV2(P,O) ((id<P>)[ZMMTRouterCenter posterForProtocol:@protocol(P) sender:nil object:O])
#endif /* ZMMTConstants_h */

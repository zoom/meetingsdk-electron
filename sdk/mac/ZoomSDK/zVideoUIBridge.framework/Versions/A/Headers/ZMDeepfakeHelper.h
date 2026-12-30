//
//  ZMDeepfakeHelper.h
//  VideoUIBridge
//

#import <zVideoUIBridge/ZMBaseHelper.h>
#import <zVideoUIBridge/ZMUser.h>
#import <Prism/ZMMutableArray.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, ZMDeepfakeDetectionStatus) {
    ZMDeepfakeDetectionStatusNone = 0,
    ZMDeepfakeDetectionStatusRiskDetected,
    ZMDeepfakeDetectionStatusRiskIgnored,
    ZMDeepfakeDetectionStatusException,
    ZMDeepfakeDetectionStatusDeclinedConsent,
};

typedef NS_ENUM(NSUInteger, ZMDeepfakeRiskViewStyle) {
    ZMDeepfakeRiskViewStyleExpanded = 0,
    ZMDeepfakeRiskViewStyleCollapsed,
    ZMDeepfakeRiskViewStyleNone,
};

@interface ZMDeepfakeHelper : ZMBaseHelper

- (BOOL)isDeepfakeEnabled;

/// Whether the Deepfake toolbar / More-menu entrance should be shown.
- (BOOL)shouldShowDeepfakeToolbarEntrance;

/// Returns the deepfake detection status for `zmUser`, transparently
/// resolving freeway-index placeholder users (e.g. the `zmUser` bound to
/// the active-speaker large cell whose `userId` is `SSB_MC_FREEWAY_INDEX`)
/// to the underlying real video user. Without this resolution the C++ API
/// would be queried with `userId == 1` and always return `None`, which is
/// why the speaker-view large cell's footer used to never show the deepfake
/// badge even though plist / thumbnail (real users) did.
- (ZMDeepfakeDetectionStatus)deepfakeStatusForUser:(ZMUser *)zmUser;
/// Shows an expanded badge for a newly reported user until the Deepfake panel
/// is opened after that user's latest status update.
- (ZMDeepfakeRiskViewStyle)tileBadgeStyleForStatus:(ZMDeepfakeDetectionStatus)status
                                              user:(ZMUser *)user;

/// Opens the Deepfake detection panel for the badge's participant.
- (void)notifyDeepfakeButtonClickedForUser:(ZMUser *)zmUser;

/// Returns risk users first, then users who declined consent, preserving source order within each group.
- (NSArray<ZMUser *> *)deepfakePriorityUsersFromArray:(NSArray<ZMUser *> *)users;
- (void)insertDeepfakePriorityUsersFrom:(NSArray<ZMUser *> *)sourceUsers into:(ZMFastOrderedSet<ZMUser *> *)targetSet;

@end

NS_ASSUME_NONNULL_END

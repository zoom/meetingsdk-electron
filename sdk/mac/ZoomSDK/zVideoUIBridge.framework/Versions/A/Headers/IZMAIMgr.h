//
//  IZMAIMgr.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMAIMgr <ZMRoutableObject>
- (void)showAIDisclaimersIfNeeded;
- (void)showSmartSummaryDisclaimerIfNeeded;
- (void)showZoomIQDisclaimerIfNeeded;
- (void)forceShowSmartSummaryDisclaimer;
- (void)forceShowZoomIQDisclaimer;
- (void)showSmartSummaryDisclaimer;
- (void)closeSmartSummaryDisclaimer;
- (void)showZoomIQDisclaimer;
- (void)closeZoomIQDisclaimer;
- (void)showRestrictSmartSummaryDisclaimer;
- (void)closeRestrictSmartSummaryDisclaimer;
- (void)showZoomRestrictIQDisclaimer;
- (void)closeZoomRestrictIQDisclaimer;
- (void)showWatchOnlyDisclaimer;
- (void)closeWatchOnlyDisclaimer;
- (void)showCustomWatchOnlyDisclaimer;
- (void)closeCustomWatchOnlyDisclaimer;
- (void)closeAIDisclaimers;
- (void)refreshVisibleAIDisclaimers;
- (BOOL)isZoomIQDisclaimerShowing;
@end

NS_ASSUME_NONNULL_END

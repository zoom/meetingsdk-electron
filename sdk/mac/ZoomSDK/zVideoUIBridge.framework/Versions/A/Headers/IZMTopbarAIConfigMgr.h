//
//  IZMTopbarAIConfigMgr.h
//  VideoUIBridge
//
//  Created by Howie Xu on 2026/1/14.
//  Copyright © 2026 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, ZMTopbarAIFeatureType) {
    ZMTopbarAIFeatureTypeOverview = 0,       // kOverview - ZMTopbarAIConfigItem
    ZMTopbarAIFeatureTypeTranscriptions,     // kTranscriptions - ZMTopbarTranscriptItem
    ZMTopbarAIFeatureTypeMyNotes,            // kMyNotes - ZMTopbarNoteConfigItem
};

/**
 * @router ZMMTShared
 */
@protocol IZMTopbarAIConfigMgr <ZMRoutableObject>

- (void)showWithPositionView:(NSView *)positionView featureType:(ZMTopbarAIFeatureType)featureType;
- (void)togglePopupWithPositionView:(NSView *)positionView featureType:(ZMTopbarAIFeatureType)featureType;
- (void)closePopupWithFeatureType:(ZMTopbarAIFeatureType)featureType;
- (void)closeAllPopups;
- (void)scheduleClosePopupWithFeatureType:(ZMTopbarAIFeatureType)featureType;
- (void)updateDataWithFeatureType:(ZMTopbarAIFeatureType)featureType;
- (BOOL)isPopupShowingWithFeatureType:(ZMTopbarAIFeatureType)featureType;

- (void)showAICRemindTip;
- (void)hideAICRemindTip;
- (BOOL)isRecapTipShowing;
- (BOOL)isCoachmarkTipShowing;
- (void)showAICRecapTip;
- (void)hideAICRecapTip;
- (void)onRecapClicked;
- (void)showAICJoinMeetingRecapTip;
- (void)hideAICJoinMeetingRecapTip;
- (void)dismissAICJoinMeetingRecapTipIfMeetingQuestionsUnavailable;

@end

NS_ASSUME_NONNULL_END

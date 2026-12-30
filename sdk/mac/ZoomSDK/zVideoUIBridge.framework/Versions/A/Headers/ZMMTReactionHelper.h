//
//  ZMMTReactionHelper.h
//  VideoUIBridge
//
//  Created by Vinson Wang on 2023/8/14.
//

#import <zVideoUIBridge/ZMBaseHelper.h>
#ifdef __cplusplus
#import <zm_conf_universal_ui/zm_conf_universal_ui_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_reaction_interface.h>
#endif

NS_ASSUME_NONNULL_BEGIN

typedef NS_OPTIONS(NSUInteger, ZMSessionOptions){
    ZMAVStatusNone = 0,
    ZMAVStatusAudioOn = 1 << 0,
    ZMAVStatusVideoOn = 1 << 1,
};

@interface ZMMTReactionHelper : ZMBaseHelper

- (BOOL)isUseAllEmojis;

- (BOOL)isFeedbackEnabled;

- (BOOL)isEmojiReactionEnabled;

- (BOOL)canSendDynamicEmojis;

- (BOOL)isDynamicEmojiEnabled;

- (BOOL)isEmojiAudibleReactionEnabled;

- (BOOL)isSupportSkinTone;

// type: CMM_NONVERBAL_FEEDBACK
- (NSUInteger)feedbackCountWithType:(int)type;

- (NSUInteger)raiseHandCount;

- (NSUInteger)brbCount;

- (BOOL)canClearAllFeedback;

- (BOOL)isWebinarEmojiReactionEnabled;

- (BOOL)isWebinarAttendeeOnlySupportViewReactions;

- (void)SetAllowWebinarEmojiReaction:(BOOL)allow;

- (BOOL)isAllowWebinarEmojiReactionEnabled;

- (BOOL)isShowMyReactionOnToolbarEnabled;

- (BOOL)isHandGestureCaptureEnabledOfLocalSetting;

- (BOOL)isHandGestureCaptureEnableOfWebSettingAndLocalSupport;

- (BOOL)isMeetingAnimatedReactionsEnable;

- (BOOL)isLottieEnable;

- (nullable NSArray *)getSelectEmojis;

- (nullable NSArray<NSDictionary *> *)getPanelOrderEmojis;

// [ZOOM-426408] Raise Hand Improvements
- (BOOL)isRaiseHandImprovementsAvaiable;

- (BOOL)isRaiseHandButtonSeparatedFromReactions;

- (BOOL)isBeRightBackFeatureEnabled;

- (BOOL)isPlayChimeWhenRaiseHand;

- (void)setIsPlayChimeWhenRaiseHand:(BOOL)isPlayChime;

- (BOOL)isSupportRaiseHandQueue;

- (BOOL)isMeetingFloatingEmojiEnabled;

#ifdef __cplusplus
- (nullable NS_ZM_CONF_UNIVERSAL_UI::IRaiseHandIndexArray *)getRaiseHandIndexArray;
#endif

- (void)toggleSelfHand;

- (BOOL)shouldShowRaiseHandConfirmation;

- (BOOL)raiseMySelfHand;

- (BOOL)lowerMySelfHand;

- (BOOL)onLowerHandWithUser:(ZMUser *)zmUser;

@end

NS_ASSUME_NONNULL_END

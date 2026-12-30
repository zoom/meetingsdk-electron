//
//  IZMConfTipMgr.h
//  VideoUI
//
//  Created by martin.yu on 9/13/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#ifndef IZMConfTipMgr_h
#define IZMConfTipMgr_h

NS_ASSUME_NONNULL_BEGIN

typedef NS_OPTIONS(NSUInteger, ZMTipType) {
    ZMTipType_None                 = 0,
    ZMTipType_Session_Default      = 1ll << 0,
    ZMTipType_Session_BOMaster     = 1ll << 1,
    ZMTipType_Session_Backstage    = 1ll << 2,
    ZMTipType_Session_NewBO        = 1ll << 3,
    ZMTipType_Session_PBO          = 1ll << 4,
    ZMTipType_Session_Common       = 0xFFFFFFFF,
    
    ZMTipType_Scene_Slient         = 1ll << 61,
    ZMTipType_Scene_Transfor       = 1ll << 62,
    
    ZMTipType_All                  = 0xFFFFFFFFFFFFFFFF,
};

typedef void(^ZMMTTipNotificationResponseBlock)(BOOL* closeTip);

@protocol ZMMTTipNotification <NSObject>
@property (nonatomic, assign) BOOL manualClose;
@property (nonatomic, assign) BOOL transformIfNeed;
@property (nonatomic, assign) BOOL flashUpdate;
@property (nonatomic, assign) BOOL announcement;
@property (nonatomic, assign) NSTimeInterval announcementDelay;
@property (nonatomic, assign) BOOL rotateAnimation;
@property (nonatomic, assign) BOOL supportSilentMode;
@property (nonatomic, assign) BOOL fadeoutAnimation;
@property (nonatomic, assign) CGFloat outTiming;//if outTiming == 0, will not auto close
@property (nonatomic, strong) NSString *title;
@property (nonatomic, strong) NSAttributedString *attributedTitle;
@property (nonatomic, strong) NSString *identifier;
@property (nonatomic, strong) NSString *actionButtonTitle;
@property (nonatomic, strong) void(^actionButtonConfigBlock)(ZMButton *actionButton);
@property (nonatomic, strong) NSString *otherButtonTitle;
@property (nonatomic, strong) NSString *actionTitle;
/// Optional explicit range of actionTitle in attributedTitle. A zero length uses the default text lookup.
@property (nonatomic, assign) NSRange actionTitleRange;
@property (nonatomic, strong) NSString *openHelpAccessibilitySuffix;
@property (nonatomic, copy) ZMMTTipNotificationResponseBlock actionButtonResponse;
@property (nonatomic, copy) ZMMTTipNotificationResponseBlock otherButtonResponse;
@property (nonatomic, copy) ZMMTTipNotificationResponseBlock clickContentResponse;
@property (nonatomic, copy) ZMMTTipNotificationResponseBlock closeResponse;
@property (nonatomic, copy) ZMMTTipNotificationResponseBlock actionTitleResponse;
@property (nonatomic, strong, nullable) NSImage *contentImage;
@property (nonatomic, strong, nullable) NSURL *contentImageURL;

@property (nonatomic, assign) ZMTipType tipType;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMConfTipMgrEx <ZMRoutableObject>
//Help to get ZMConfTipMgrEx Object, don't add any function
//Any function should add into IZMConfTipMgr protocol
@end

/**
 * @router ZMMTShared
 */
@protocol IZMConfTipMgr <ZMRoutableObject>
#ifdef __VideoUIExTarget__
@optional
#endif

- (void)closeBOAttendeeUnassignTip;
- (void)showBOBroadcastWithMessage:(NSString *)message;
- (void)showBOBroadcastVoiceTipWithMessage:(NSString *)message outTiming:(CGFloat)timing;
- (void)closeBOBroadcastVoiceTip;

//The following methods need to be implemented in ZMConfTipMgr.

- (id<ZMMTTipNotification>)newTipNotification;

- (NSString*)deliverTipNotification:(id<ZMMTTipNotification>)tip;
- (BOOL)isTipExistsWithIdentifier:(NSString *)tipIdentifier;
- (void)updateTipAttributedTitle:(NSAttributedString *)attributedTitle WithIdentifier:(NSString *)tipIdentifier;
- (void)removeTipWithIdentifier:(NSString *)tipIdentifier;
- (void)setNeedRelayoutTips:(BOOL)needed;

- (void)showlTip:(NSString *)tipString
     manualClose:(BOOL)close
       outTiming:(float)times
      identifier:(nullable NSString *)tipIdentifier;

- (void)showTip:(NSString *)tipString
     manualClose:(BOOL)close
    clickDismiss:(BOOL)dismiss
       outTiming:(float)times
      identifier:(nullable NSString *)tipIdentifier;

- (void)showTip:(NSString *)tipString
     manualClose:(BOOL)close
    clickDismiss:(BOOL)dismiss
       outTiming:(float)times
    announcement:(BOOL)announcement
         tipType:(ZMTipType)type
      identifier:(nullable NSString *)tipIdentifier;

//ZOOM-360254
- (void)showGatewayTip;
- (void)showForceVBSuccessTip;
- (void)showEncryptionKeyUpdatedTip;

- (void)showLivestreamDisclamier;
- (void)hideLivestreamDisclamier;
- (void)updatePreparingLiveStreamToThirdPartyWebsiteTip:(BOOL)tagToShow;

// Media stream (ZSS / RTMS) common disclaimer
- (void)showMediaStreamDisclaimerWithTitle:(NSString *)title
                                      info:(NSString *)info
                              disclaimerID:(NSString *)disclaimerID
                                noticeType:(NSInteger)noticeType
                                 gwFeature:(NSInteger)gwFeature
                  shouldAgreeAIDisclaimers:(BOOL)shouldAgreeAIDisclaimers;
- (void)agreeAIDisclamiers:(BOOL)bAgree;

// Closed caption related tips
- (void)showClosedCaptionDisclamier;
- (void)showCloseCaptionEnabledTip;
- (void)hideCloseCaptionEnabledTip;
- (void)updateCloseCaptionEnabledTip;

- (void)showCompanionRspAgreedTip:(NSString *)userName;
- (void)showCompanionRspDeclinedTip:(NSString *)userName;

- (void)showVoiceTranslatorListenerModeTip:(BOOL)started;
- (void)showVoiceTranslatorSpeakerModeTip:(BOOL)started forOthers:(BOOL)forOthers;

// Zoom AI Companion / Summary tips (same pattern as Closed Caption disclaimer APIs)
- (void)showSummaryUpgradePlanTip:(NSString *)title urlStr:(NSString *)urlStr;
- (void)showAICStartTip;
- (void)hideAICStartTip;
- (void)showWorkflowOnTip;
- (void)hideWorkflowOnTip;
- (void)showAICStopTip;
- (void)hideAICStopTip;
- (void)showAICRestrictedStopTip:(NSString *)text;
- (void)hideAICRestrictedStopTip;

// Deepfake notifications are hosted by VideoUI and requested through Bridge.
- (void)showDeepfakeEnabledTip;
- (void)hideDeepfakeEnabledTip;
- (void)showDeepfakeDisabledTip;
- (void)hideDeepfakeDisabledTip;
- (void)showDeepfakeParticipantLimitTipWithText:(NSString *)text;
- (void)hideDeepfakeParticipantLimitTip;
- (void)showDeepfakeEffectDisabledTipWithText:(NSString *)text identifier:(NSString *)identifier;
- (void)hideDeepfakeEffectDisabledTipWithIdentifier:(NSString *)identifier;

- (void)showSummaryDisclamier;
- (void)showZoomIQDisclamier;
- (void)showPollSubmittedWithMessage:(NSString *)message;

- (void)showStudioRecordingStartTip;
- (void)showPinningUnavailableTip:(NSString *)text;

@optional
#ifdef __VideoUIExTarget__
@required
#endif
//The following methods need to be implemented in ZMConfTipMgrEx.
- (void)showDragWallViewTipIfNeed;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMConfTipMgr_h */

//
//  ZMConfSession.h
//  VideoUIBridge
//
//  Created by geno.chen on 2022/6/17.
//

#import <Foundation/Foundation.h>
#import <stdint.h>
#import <zVideoUIBridge/ZMUIConstants.h>
#import <zVideoUIBridge/ZMMTClipsHelper.h>
#import <zVideoUIBridge/ZMMTCCHelper.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMConfHelper;
@class ZMRecordHelper;
@class ZMMTAudioHelper;
@class ZMUserHelper;
@class ZMVideoHelper;
@class ZMBOHelper;
@class ZMMTSummaryHelper;
@class ZMMTCoachMarkHelper;
@class ZMMTQueriesHelper;
@class ZMMTInterpretHelper;
@class ZMMTVoiceTranslationHelper;
@class ZMMTCCHelper;
@class ZMMTChatHelper;
@protocol IZMMTPinVideoMgr;
@protocol IZMMTStudioHelper;
@class ZMMTCallCenter;
@class ZMMTConfigHelper;
@class ZPConfHelper;
@class ZMPBOHelper;
@class ZMMTReactionHelper;
@class ZMMTClinicalNoteHelper;
@class ZMMTArchiveHelper;
@class ZMMTAudioUUIHelper;
@class ZMMTShareHelper;
@class ZMMTMeetingInfoHelper;
@class ZMMTGRHelper;
@class ZMMTRemoteControlHelper;
@class ZMMTSlideControlHelper;
@class ZMMTRemoteSupportHelper;
@class ZMMTAnnotationHelper;
@class ZMMTNewTranscriptHelper;
@class ZMMTOnlineBusinessHelper;
@class ZMMTCameraControlHelper;
@class ZMDocHelper;
@class ZMDeepfakeHelper;

@interface ZMConfSession : NSObject <NSCopying>

@property(assign) ZMConfInstType sessionType;
@property(copy) NSString* identifier;
@property(assign) NSInteger roomID;//eg:new BO roomID
@property(assign) uint32_t confInstId;//MainConf dispatcher instance id

- (instancetype)initWithID:(NSString*)identifier;
+ (instancetype)sessionWithID:(NSString*)identifier;
+ (instancetype)mainConfSessionWithConfInstId:(uint32_t)confInstId;

@property(nonatomic,readonly, weak) ZMConfHelper* zmConfHelper;
@property(nonatomic,readonly, weak) ZMRecordHelper* recordHelper;
@property(nonatomic,readonly, weak) ZMMTAudioHelper* zmAudioHelper;
@property(nonatomic,readonly, weak) ZPConfHelper* zpConfHelper;
@property(nonatomic,readonly, weak) ZMUserHelper* zmUserHelper;
@property(nonatomic,readonly, weak) ZMVideoHelper* zmVideoHelper;
@property(nonatomic,readonly, weak) ZMMTInterpretHelper* zmInterpretHelper;
@property(nonatomic,readonly, weak) ZMMTVoiceTranslationHelper* voiceTranslationHelper;
@property(nonatomic,readonly, weak) ZMMTCCHelper* ccHelper;
@property(nonatomic,readonly, weak) ZMMTNewTranscriptHelper* transcriptHelper;
@property(nonatomic,readonly, weak) ZMBOHelper* zmBOHelper;
@property(nonatomic,readonly, weak) ZMMTQueriesHelper* zmQueriesHelper;
@property(nonatomic,readonly, weak) ZMMTSummaryHelper* zmSummaryHelper;
@property(nonatomic,readonly, weak) ZMMTCoachMarkHelper* zmCoachMarkHelper;
@property(nonatomic,readonly, weak) id<IZMMTStudioHelper> studioHelper;
@property(nonatomic,readonly, weak) ZMMTClipsHelper *clipsHelper;
@property(nonatomic,readonly, weak) id<IZMMTPinVideoMgr> pinVideoMgr;
@property(nonatomic,readonly, weak) ZMMTChatHelper *zmChatHelper;
@property(nonatomic,readonly, weak) ZMMTCallCenter *callCenter;
@property(nonatomic,readonly, weak) ZMMTConfigHelper* configHelper;//local config
@property(nonatomic,readonly, weak) ZMPBOHelper* zmPBOHelper;
@property(nonatomic,readonly, weak) ZMMTReactionHelper* reactionHelper;
@property(nonatomic,readonly, weak) ZMMTClinicalNoteHelper* clinicalNoteHelper;
@property(nonatomic,readonly, weak) ZMMTAudioUUIHelper* audioUUIHelper;
@property(nonatomic,readonly, weak) ZMMTArchiveHelper* archiveHelper;
@property(nonatomic,readonly, weak) ZMMTShareHelper* shareHelper;
@property(nonatomic,readonly, weak) ZMMTRemoteControlHelper* rcHelper;
@property(nonatomic,readonly, weak) ZMMTSlideControlHelper* scHelper;
@property(nonatomic,readonly, weak) ZMMTRemoteSupportHelper* rsHelper;
@property(nonatomic,readonly, weak) ZMMTAnnotationHelper* annoHelper;
@property(nonatomic,readonly, weak) ZMMTMeetingInfoHelper* meetingInfoHelper;
@property(nonatomic,readonly, weak) ZMMTGRHelper* grHelper;
@property(nonatomic,readonly, weak) ZMMTOnlineBusinessHelper* onlineBusinessHelper;
@property(nonatomic,readonly, weak) ZMMTCameraControlHelper *cameraControlHelper;
@property(nonatomic,readonly, weak) ZMDocHelper *zmDocHelper;
@property(nonatomic,readonly, weak) ZMDeepfakeHelper *deepfakeHelper;

- (void)startSession;
- (void)stopSession;

@property(assign) BOOL isReady;
@property(assign) BOOL isLeave;
@property(nonatomic,readonly, copy) NSString* sessionName;

+ (instancetype)aicSession;
+ (instancetype)defaultSession;
+ (instancetype)backstageSession;
+ (instancetype)boMasterSession;
+ (instancetype)currentSession;

+ (instancetype)commonSession;//just use in forceUpdate
+ (instancetype)transitionSession;//just use in transition, not a real confInst
+ (instancetype)nullSession;//just use in session life change, not a real confInst
+ (instancetype)silentSession;//just use in session life change, not a real confInst

- (BOOL)isDefaultSession;
- (BOOL)isBackstageSession;//GR
- (BOOL)isBOMasterSession;
- (BOOL)isCurrentSession;
- (BOOL)isNewBOSession;//newBO
- (BOOL)isPBOSession;

- (BOOL)isTransitionSession;
- (BOOL)isSilentSession;
- (BOOL)isRealSession;

@end

NS_ASSUME_NONNULL_END

#if defined(__cplusplus) && __has_include(<zm_conf_universal_ui/zm_conf_universal_ui_api.h>) && __has_include(<zm_conf_universal_ui/zm_conf_universal_ui_interface.h>)
#import <zm_conf_universal_ui/zm_conf_universal_ui_api.h>
#import <zm_conf_universal_ui/zm_conf_universal_ui_interface.h>
@interface ZMConfSession(universalUI)
@property(readonly) NSInteger cmmConfInstType;//CmmConfInstType
@property(readonly) NS_ZM_CONF_UNIVERSAL_UI::ConfInstParam confInstParam;
+ (instancetype _Nullable)sessionWithConfInstParam:(NS_ZM_CONF_UNIVERSAL_UI::ConfInstParam)param;
@end
#endif

//
//  ZMConfHelper.h
//  SaasBeeConfUIModule
//
//  Created by John on 15/2/14.
//  Copyright (c) 2015 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <stdint.h>
#import <zVideoUIBridge/ZMUIConstants.h>
#import <zVideoUIBridge/ZMBaseHelper.h>
#import <zm_conf_universal_ui/zm_conf_universal_ui_api.h>
#import <zm_conf_universal_ui/zm_conf_uui_online_business_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_ui_collection_interface.h>
#import <zm_conf_universal_ui/psl/zm_conf_uui_psl_api.h>
#import <zm_conf_universal_ui/zm_conf_uui_cc_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_clinical_note_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_aic_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_transcript_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_ai_interpretation_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_share_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_reaction_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_archive_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_participant_list_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_join_session_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_layout_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_audio_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_video_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_bo_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_watermark_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_leave_session_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_meeting_info_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_chat_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_toolbar_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_best_layout_api.h>
#import <zm_conf_universal_ui/zm_conf_uui_aic_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_notes_interface.h>
#import <zm_conf_universal_ui/zm_conf_uui_voice_recorder_interface.h>
#import <zm_conf_universal_ui/ui_collection/zm_conf_uui_conf_user_action_api.h>
#import <zm_conf_universal_ui/ai_feature/zm_conf_uui_ai_feature_api.h>
#import <zVideoApp/CmmPollModuleAPI.h>
#import <zm_conf_universal_ui/disclaimer/zm_conf_uui_disclaimer_api.h>
#import <zm_conf_universal_ui/zm_conf_uui_string_interface.h>
#define ZUUI NS_ZM_CONF_UNIVERSAL_UI
#define PLIST ns_uui_participant_list

namespace ns_zoom_messager {
class IZoomMessenger;
};

using namespace CmmQA;
using namespace CmmChat;
@interface ZMConfHelper : ZMBaseHelper

+ (ICmmConfMgrAPI*)getConfApi;
+ (ICmmConfInst*)getCurrentMainConfInst;
+ (ICmmConfInst*)getMainConfInstWithConfInstId:(uint32_t)confInstId;
+ (ICmmConfContext*)getConfContext;
+ (ICmmConfStatus*)getConfStatusObject;
+ (BOOL)isParticipantListHoverProfileCardEnabled;
+ (ICmmVideoAPI*)getVideoApi;
+ (ICmmVideoBkgndImageMgr*)getVBApi;
+ (ICmmAudioAPI*)getAudioApi;
+ (IZoomRaiseHandInWebinar*)getWebinarHandApi;
+ (IZoomQAComponent*)getQAComponent;
+ (ICmmBOMgrAPI*)getBOMgrApi;
+ (IZoomChatInWebinar*)getWebinarChatComponent;
+ (CmmPoll::ICmmPollAPI*)getPollApi;
+ (ICmmFeedbackMgrAPI*)getFeedbackApi;
+ (ISBMeetingItem*)getMeetingItem;
+ (ICmmChatComponent*)getChatAPIObj;//ZOOM-14788
+ (ICmmRecordAPI*)getRecordApi;//[Zoom-16564]
+ (ICmmLocalRecordAPI*)getLocalRecordApi;
+ (ICmmStudioRecordAPI*)getStudioRecordApi;
//+ (CMM_SHARESTATUS)getShareStatus;//[Zoom-16564]
+ (ICmmInterpretationMgr *)getInterpretationObj;//ZOOM-73504
+ (ICmmSceneBkgndMgr *)getSceneBkgndApi;//ZOOM-261363
#ifdef ENABLE_ZAPP
+ (IZappService*)getZappAPI;
+ (IZappJSRegister *)getZappJsRegisterInterface;
#endif
+ (ICmmConfAppAPI*)getConfAppApi;//ZOOM-266431
+ (ICmmGRMgrAPI *)getGRMgrApi;
+ (zm::multi_conf_ins::IFeature *)getGRFeatureApi;
+ (ICmmConfInst *)getBackstageInst;
+ (ICmmWebAgentAPI*)getWebAgentAPI;
+ (ICmmConfEventTrackingAPI *)getEventTrackingAPI;
+ (ISBPTAppAPI*)getPtAppAPI;//ZOOM-381157
+ (IZoomMessenger*)getMessageAPI;
+ (ICmmConfJoiner*)getConfJoinerAPI;
+ (ICmmQAApi*)getQAApi;//jeffery add
#pragma mark - WebinarBO
+ (zm::new_bo::INewBOManager *)getNewBOMgrApi;
+ (zm::multi_conf_ins::IFeature *)getNewBOFeatureApi;
+ (zm::new_bo::IBOControl *)getNewBOControlApi;
+ (zm::new_bo::IBOMainConf *)getNewBOMainConfApi;
#pragma mark - PBO
+ (zm::pbo::IPBOManager *)getPBOMgrApi;
+ (zm::multi_conf_ins::IFeature *)getPBOFeatureApi;
+ (zm::pbo::IPBOControl *)getPBOControlApi;
+ (zm::pbo::IPBOMainConf *)getPBOMainConfApi;

#pragma mark - Clips
- (ICmmClipsShareApi *)getShareClipsAPI;

- (ICmmConfInst *)getConfInst;
- (ICmmConfContext*)getConfInstContext;
- (ICmmConfStatus*)getConfInstStatusObject;
- (CmmUInt32)getConfInstId;
- (ICmmVideoAPI*)getConfInstVideoApi;
- (ICmmAudioAPI*)getConfInstAudioApi;
- (ISBPTAppAPI*)getConfInstPtAppAPI;

- (ICmmShareMgr *)getConfInstShareMgr;
- (ICmmASShareMgr *)getConfInstASShareMgr;
- (ICmmShareConfig *)getConfInstShareConfig;
- (ICmmASSharePortMgr *)getConfInstASSharePortMgr;
- (ICmmASShareSourceMgr *)getConfInstASShareSourceMgr;
- (ICmmASShareRenderMgr *)getConfInstASShareRenderMgr;
- (ICmmASShareRender *)getConfInstASShareRenderByViewHandle:(NSView *)view;
- (ICmmASSharePort *)getConfInstDefaultASSharePort;
- (ICmmAnnotationAPI *)getConfInstAnnotationAPI;

- (IZoomRaiseHandInWebinar*)getConfInstWebinarHandApi;
- (IZoomQAComponent*)getConfInstQAComponent;
- (CmmQA::ICmmQAApi *)getConfInstQAApi;
- (IZoomChatInWebinar*)getConfInstWebinarChatComponent;
- (CmmPoll::ICmmPollAPI*)getConfInstPollApi;
- (ICmmFeedbackMgrAPI*)getConfInstFeedbackApi;
- (ISBMeetingItem*)getConfInstMeetingItem;
- (ICmmChatComponent*)getConfInstChatAPIObj;
- (ICmmRecordAPI*)getConfInstRecordApi;
//- (CMM_SHARESTATUS)getConfInstShareStatus;//[Zoom-16564]
- (ICmmInterpretationMgr *)getConfInstInterpretationObj;//ZOOM-73504
- (ICmmSignInterpretationMgr *)getConfInstSignInterpretationObj;//ZOOM-330475
- (ICmmAIInterpretationMgrAPI *)getConfInstAIInterpretationObj;
- (ICmmWhiteboardAPI*)getConfInstWhiteboardApi;
- (ICmmZoomNotesApi*)getConfInstNotesApi;
- (ICmmLTTAPI *)getLTTApi;//ZOOM-283768
- (ICmmMeetingTranscriptAPI *)getMeetingTranscriptAPI;
- (ICmmStudioAPI *)getStudioApp;
- (IZoomLaunchConfParameter *)getLanuchConfParamenter;
#pragma mark - newBO
- (zm::new_bo::IBOControl *)getNewBOControlApi;
- (std::shared_ptr<zm::new_bo::IBOList>)getNewBOListApi;
- (std::shared_ptr<zm::new_bo::IBORoom>)getNewBORoomApi;
#pragma mark - NextBO
- (std::shared_ptr<zm::new_bo::IPlan>)getNextBOControlApi;
- (std::shared_ptr<zm::new_bo::IBOList>)getNextBOListApi;

- (zm::multi_conf_ins::IFeature *)getPBOFeatureApi;
- (zm::pbo::IPBOControl *)getPBOControlApi;
- (std::shared_ptr<zm::pbo::IPBORoom>)getPBORoomApi;

#pragma mark - Docs
- (zm::docs::ICmmZoomDocsAPI *)getConfDocsAPI;

#pragma mark - ConfUniversalUI
+ (ZUUI::IZmConfUniversalUi*)getConfUniversalUI;
#pragma mark - AIC
+ (ZUUI::IAicUniversalUi *)getAicUniversalUi;
#pragma mark - Closed Caption
+ (ZUUI::ICCUniversalUi *)getCCUniversalUi;
+ (ZUUI::ILTTUniversalUi *)getLTTUniversalUi;
#pragma mark - Transcript
+ (ZUUI::ITranscriptUniversalUi*)getTranscriptUniversalUI;
#pragma mark - AI Interpretation
+ (ZUUI::IUuiVoiceTranslationApi*)getVoiceTranslationApi;
#pragma mark - Share
+ (ZUUI::IShareUniversalUi*)getShareUniversalUI;
#pragma mark - RaiseHand
+ (ZUUI::IRaiseHandUniversalUi *)getRaiseHandUniversalUI;
+ (ZUUI::IRaiseHandIndexMgr *)getRaiseHandIndexMgr;
#pragma mark - ProcessEmoji
+ (ZUUI::IProcessEmojiUniversalUi *)getProcessEmojiUniversalUI;
#pragma mark - Archive
+ (ZUUI::IArchiveUniversalUi *)getArchiveUniversalUi;
#pragma mark - IParticipantPanelUI
+ (ZUUI::IParticipantListUniversalUi*)getPlistUUI;
+ (ZUUI::PLIST::IParticipantPanelLogic *)getPlistLogic;
+ (ZUUI::PLIST::IUuiPlistListLogic *)getPlistListLogic;
+ (ZUUI::IUuiPlistCoachMarkLogic *)getPlistCoachMarkLogicWithType:(ZUUI::UuiPlistCoachMarkType)type;
+ (ZUUI::IUuiConfUserActionLogic *)getPlistUserActionLogic;
+ (ZUUI::IUuiConfUserActionLogic *)getPlistActionLogicWithType:(UuiPlistItemType)type;
+ (ZUUI::PLIST::IUuiPlistItemLogic *)getPlistJoinedItemLogic;
+ (ZUUI::PLIST::IUuiPlistItemLogic *)getPlistAttendeeItemLogic;
#pragma mark - OnlineBusiness
+ (ZUUI::IOnlineBusinessUniversalUi *)getOnlineBusinessUniversalUi;
+ (ZUUI::IWebinarFreetrialUniversalUi *)getWebinarFreetrialUniversalUi;
+ (ZUUI::ILargeMeetingUpSellUniversalUi *)getLargeMeetingUpSellUniversalUi;
+ (ZUUI::IZpnsCommonNoticeUniversalUi *)getZpnsCommonNoticeUniversalUi;
#pragma mark - BO
+ (ZUUI::IBOUniversalUi *)getBOUniversalUI;
#pragma mark - Join Session
+ (ZUUI::IJoinSessionUniversalUi*)getJoinSessionUUI;
#pragma mark - Layout
+ (ZUUI::ILayoutUniversalUi *)getLayoutUniversalUI;
+ (ZUUI::IUuiBestLayoutApi *)getBestLayoutApi;
#pragma mark - Audio
+ (ZUUI::IAudioUniversalUi *)getAudioUUI;
#pragma mark - UICollection
+ (ZUUI::IUiCollectionUniversalUi *)getUICollectionUUI;
+ (ZUUI::IConfUserActionUniversalUi *)getUserActionUUI;
+ (ZUUI::IMeetingControlUniversalUi *)getMeetingControlUUI;
+ (ZUUI::IUuiMeetingInfoApi *)getMeetingInfoApi;
+ (ZUUI::IUuiMeetingInfoPanelLogic *)getMeetingInfoPanelLogic;
+ (ZUUI::IUuiHostToolWindowLogic *)getHostToolWindowLogic;
+ (ZUUI::IUuiHostToolPanelLogic *)getHostToolPanelLogic;
+ (ZUUI::IUuiSettingWindowLogic *)getSettingWindowLogic;
+ (ZUUI::IUuiSettingDisplayPanelLogic *)getSetingDisplayPanelLogic;
// To receive changes, register an IUuiMeetingColorModeSink through
// +getMeetingControlUUI.
+ (ZUUI::UuiMeetingColorMode)getMeetingColorMode;

#pragma mark - Video
+ (ZUUI::IVideoPortUniversalUi *)getVideoPortUUI;
+ (ZUUI::IUuiVideoPortLogic *)getVideoPortLogic;
+ (ZUUI::IUuiConfUserActionLogic *)getVideoUserActionLogic;
#pragma mark - Toolbar
+ (ZUUI::IToolbarUniversalUi *)getToolbarUUI;
+ (ZUUI::IMainToolbarLogic *)getMainToolbarLogic;
+ (ZUUI::IPresentToolbarLogic *)getPresentToolbarLogic;
#pragma mark - Watermark
+ (ZUUI::IWatermarkUniversalUi *)getWatermarkUUI;
#pragma mark - leaveMeeting
+ (ZUUI::ILeaveSessionUniversalUi *)getLeaveSessionUniversalUi;
#pragma mark - VoiceRecord
+ (ZUUI::IVoiceRecorderUniversalUi *)getVoiceRecordUUI;
+ (ZUUI::IVoiceNotesMeetingProcessUi *)getVoiceNotesMeetingProcessUi;
#pragma mark - AiFeature / Deepfake
+ (ZUUI::IUuiAiFeatureApi *)getAiFeatureApi;
+ (ZUUI::IUuiDeepfakeApi *)getDeepfakeApi;
// YES when video filters / studio effects should be disabled,
// i.e. deepfake gateway is running AND the disclaimer has been agreed.
// Drives item-level `showDisable` for VideoFilter / StudioEffect / ColorItem.
- (BOOL)isDeepfakeEffectsDisabled;
#pragma mark - Disclaimer
+ (ZUUI::IUuiDisclaimerApi *)getDisclaimerApi;
+ (ZUUI::IUuiCustomDisclaimerApi *)getCustomDisclaimerApi;

#pragma mark - String
+ (ZUUI::IUuiStringApi *)getStringApi;
@end

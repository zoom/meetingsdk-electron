#ifndef ZUI_CLIENT_EX_API_H_
#define ZUI_CLIENT_EX_API_H_

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "cmmlib/CmmMessageQueueBase.h"
#include "setting_panel_phone.h"
#include "setting_panel_sipphone.h"
#include "zUIClient/zui_video_mgr_hub_interface.h"
#include "zUIClient/i_post_meeting_asset_mgr.h"
#include "zUIClient/i_promote_chat_dialog_mgr.h"
#include "zUIClient/i_meeting_extended_dialog_mgr.h"
#include "zUIClient/idownload_mobile_app_controller.h"

namespace zui {
class View;
class ZUIWindow;
}

class IZuiRecordMeetingEventHandler;
class VoicemailDropdownManager;

// CMM module ID for the on-demand zUI extension framework.
#define __CLIENT_ID_ZUI_CLIENT_EX_MODULE__ "com.zoomus.module.zUIClientEx"

// CMM interface ID exposed by zUIClientEx.
#define CLASS_ID_IZUI_CLIENT_EX_API "zoomus.class.IZUIClientExAPI"

class IZUIClientExAPI {
public:
    virtual ~IZUIClientExAPI() = default;

    // The returned view is owned by the caller through shared_ptr. Phone panel
    // and data-model implementations live in zUIClientEx; callers access them
    // through this CMM provider instead of linking implementation symbols.
    virtual std::shared_ptr<zui::View> CreateSettingPanelPhone() = 0;
    virtual std::shared_ptr<zui::View> CreateSettingPanelSIPPhone() = 0;
    virtual std::shared_ptr<zui::View> CreateSettingPanelLanguage() = 0;
    virtual std::shared_ptr<zui::View> CreateSettingPanelLanguageAdvanced() = 0;

    enum class LanguagePanelOperation : unsigned short {
        kInitialize,
        kSyncMeetingSpeakingLanguage,
        kSyncTranslatedLanguage,
        kUpdatePanelState,
        kRefreshAllPanelState,
        kRefreshAdvancedPanelState,
    };

    virtual bool RunLanguagePanelOperation(
        LanguagePanelOperation operation) = 0;

    // Phone model callbacks that need implementation from the on-demand
    // framework. The operation enum is a closed allowlist; callers pass typed
    // scalar/string data and never call a zUIClientEx symbol directly.
    enum class PhoneModelOperation : unsigned short {
        kCloseDialog,
        kPopupDialog,
        kInitPhoneModel,
        kRequestAllCallHandlingSetting,
        kEnterPhoneAudioSettingsPage,
        kExitPhoneAudioSettingsPage,
        kEnsurePhoneAudioDevicePolicySinkRegistered,
        kStopPhoneAudioDevicePolicySink,
        kDisconnectPhoneScreenLockSettings,
        kRebindPhoneSettings,
        kOnUnselect,
        kSetPhoneAudioPlayer,
        kNotifyCallOverflowPolicy,
        kApplyBlocklistFeatureOptions,
        kOpenVoicemailGreetingFromReminder,
    };

    struct PhoneModelOperationData {
        int value0 = 0;
        int value1 = 0;
        CmmInt64 value64 = 0;
        bool flag0 = false;
        bool flag1 = false;
        std::string text0;
        std::string text1;
        std::vector<CmmInt32> integers;
        std::vector<CPhoneSettingDataModel::BlockedItem> blocked_items;
        std::vector<NS_SIPCALL_APP::CmmCallHandlingPhoneNumberCountry> countries;
        VoicemailDropdownManager* dropdown = nullptr;
        std::shared_ptr<zui::ZUIWindow> window;
        std::shared_ptr<zui::ISettingPanelPhoneAudioPlayer> audio_player;
    };

    // The full Phone controller is owned by Ex; external state is available
    // directly from GetPhoneSettingData() in the minimal framework. Do not
    // retain the full controller across Ex unload. The SIP model is minimal.
    virtual CPhoneSettingDataModel* GetPhoneDataModel() = 0;
    virtual CSIPPhoneSettingDataModel* GetSIPPhoneDataModel() = 0;

    virtual bool RunPhoneModelOperation(
        PhoneModelOperation operation,
        const PhoneModelOperationData& input,
        PhoneModelOperationData& output) = 0;

    // Record-meeting operations used by native modules. The implementation
    // stays in zUIClientEx; callers must not include or instantiate the
    // concrete IMRecordMettingZuiMgr.
    virtual void RegisterRecordMeetingEventHandler(
        IZuiRecordMeetingEventHandler* handler) = 0;
    virtual void RequestStartRecordMeeting(CmmBool is_3p_meeting) = 0;
    virtual void SetRecordMeetingMicPermission(CmmBool can_access) = 0;

    // Full-only manager lifecycle. These calls are idempotent so minimal
    // package hubs can call them during their normal Init/Uninit flow and
    // remain safe when the on-demand framework is not loaded yet.
    virtual void InitVideoManagers() = 0;
    virtual void TermVideoManagers() = 0;

    virtual IZUVoiceTranslationMgr* GetMeetingVoiceTranslationMgr() = 0;
    virtual IZUIMeetingAiFeaturesMgr* GetMeetingAiFeaturesMgr() = 0;
    virtual IZUIMeetingTranscriptMgr* GetMeetingTranscriptMgr() = 0;
    virtual IZUIMeetingClinicalNoteMgr* GetMeetingClinicalNoteMgr() = 0;
    virtual IZUIMeetingLanguageMgr* GetMeetingLanguageMgr() = 0;
    virtual IZUILowerThirdSettingsMgr* GetLowerThirdSettingsMgr() = 0;
    virtual IZUIDocSharePermissionDialogMgr* GetDocSharePermissionDialogMgr() = 0;

    virtual void InitLeaveMeetingManagers() = 0;
    virtual void TermLeaveMeetingManagers() = 0;
    virtual IPostMeetingAssetMgr* GetPostMeetingAssetMgr() = 0;
    virtual IPromoteChatDialogMgr* GetPromoteChatDialogMgr() = 0;
    virtual IMeetingExtendedDialogMgr* GetMeetingExtendedDialogMgr() = 0;

    virtual IDownloadMobileAppController* GetDownloadMobileAppController() = 0;
    virtual void CloseDownloadMobileAppDialog() = 0;
    virtual void CloseFirstExperienceDialog() = 0;

    struct UploadRecordProgressData {
        std::string title;
        float progress = 0.0f;
        bool paused = false;
    };

    class IUploadRecordPopup {
    public:
        virtual ~IUploadRecordPopup() = default;

        virtual void SetUploadingState(std::function<void()> on_pause) = 0;
        virtual void SetProgressData(
            const std::vector<UploadRecordProgressData>& data) = 0;
        virtual void ShowDialog() = 0;
        virtual void CloseDialog() = 0;
        virtual bool IsUploading() const = 0;
        virtual bool IsDialogVisible() const = 0;
        virtual void UpdateProgressValue(std::size_t index,
                                         float progress) = 0;
        virtual void SetPausedState(bool paused,
                                    std::function<void()> on_toggle) = 0;
        virtual void ShowSuccessState() = 0;
        virtual void ShowFailureState(bool can_retry,
                                      std::function<void()> on_retry) = 0;
        virtual void SetInMeetingState() = 0;
    };

    // The returned interface is owned by zUIClientEx and remains valid until
    // DestroyUploadRecordPopup() or module termination. The caller must not
    // delete it or retain it across module unload.
    virtual IUploadRecordPopup* GetUploadRecordPopup() = 0;
    virtual void DestroyUploadRecordPopup() = 0;
};

// Query the currently loaded zUIClientEx provider. This function is safe to
// call before the on-demand framework is available and returns nullptr then.
inline IZUIClientExAPI* QueryZUIClientExAPI()
{
Cmm::ICmmMessageQueueService* service = Cmm::CmmMQ_GetService();
if (service == nullptr) {
return nullptr;
    }

    Cmm::ICmmMessageQueueClient* client =
        service->QueryClient(__CLIENT_ID_ZUI_CLIENT_EX_MODULE__);
if (client == nullptr) {
return nullptr;
    }

    void* api = client->QueryInterface(CLASS_ID_IZUI_CLIENT_EX_API);
return static_cast<IZUIClientExAPI*>(api);
}

inline CPhoneSettingDataModel* QueryZUIClientExPhoneDataModel()
{
    IZUIClientExAPI* api = QueryZUIClientExAPI();
    return api == nullptr ? nullptr : api->GetPhoneDataModel();
}

inline CSIPPhoneSettingDataModel* QueryZUIClientExSIPPhoneDataModel()
{
    IZUIClientExAPI* api = QueryZUIClientExAPI();
    return api == nullptr ? nullptr : api->GetSIPPhoneDataModel();
}

inline bool RunZUIClientExPhoneModelOperation(
    IZUIClientExAPI::PhoneModelOperation operation,
    const IZUIClientExAPI::PhoneModelOperationData& input = {},
    IZUIClientExAPI::PhoneModelOperationData* output = nullptr)
{
    IZUIClientExAPI* api = QueryZUIClientExAPI();
    if (api == nullptr) {
        return false;
    }
    IZUIClientExAPI::PhoneModelOperationData ignored;
    return api->RunPhoneModelOperation(operation, input,
                                       output == nullptr ? ignored : *output);
}

inline bool RunZUIClientExLanguagePanelOperation(
    IZUIClientExAPI::LanguagePanelOperation operation)
{
    IZUIClientExAPI* api = QueryZUIClientExAPI();
    return api != nullptr && api->RunLanguagePanelOperation(operation);
}

#endif  // ZUI_CLIENT_EX_API_H_

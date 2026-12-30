#pragma once

#include "zUIClient/zUI_stdafx.h"
#include "zUIClient/zui_client_data_define.h"
#include "zSipCallModule/phone_namespace.h"

NS_SIPCALL_APP_START
enum class OverflowType : CmmInt32;
NS_SIPCALL_APP_END

struct VoicemailGreetingPolicyAndOp{
  zui::State<bool> _enableVoicemailGreeting = true;
  zui::State<bool> _personalAudioLibrary = true;
  zui::State<bool> _personalVoicemailAndVideoMail = true;
  zui::State<bool> _enableToReachAnOperator = true;
  zui::State<bool> _enableToEditCallHandingSetting = true;
  zui::State<bool> _enableUploadFile = true;
  zui::State<bool> _enableCallOverflow = true;
  zui::State<NS_SIPCALL_APP::OverflowType> _callOverflowType;
  zui::State<bool> _checkVoicemailsOverPhone = true;
  // op
  zui::State<bool> _enableMultiTts = true;
  zui::State<bool> _enableExternalContact = true;
  zui::State<bool> _displayAdditionalIVR = true;
  zui::State<bool> _enableHolidayHours = false;
};

// Shared values are owned by zUIClient. Creating or updating them never loads
// zUIClientEx, registers phone-service listeners, or creates a view.
class ZUIClient_API PhoneSettingData
{
public:
  void ClearUIHandlers();
  void ClearCrossModuleData();

  struct BlockedItem {
    std::string id;
    std::string e164number;
    std::string numberType;
    std::string numberName;
    std::string number;
    bool canUnblock = true;

    bool operator==(const BlockedItem& other) const {
      return id == other.id
        && e164number == other.e164number
        && numberType == other.numberType
        && numberName == other.numberName
        && number == other.number
        && canUnblock == other.canUnblock;
    }
  };
  void UpdateBlockedItems(const std::vector<BlockedItem>& items);

  enum class AddressStatus {
    kNull,
    kDefault,
    kDetected,
  };
  struct EmergAddrStatusProperty : public ControlBasePropertyWithVisible<std::string> {
    zui::State<AddressStatus> _status = AddressStatus::kNull;

    EmergAddrStatusProperty() {}
    EmergAddrStatusProperty(AddressStatus status) {
      this->operator=(status);
    }

    EmergAddrStatusProperty& operator=(AddressStatus status) {
      _status = status;
      _visible = AddressStatus::kNull != status;
      if (AddressStatus::kDefault == status)
        _value = "DEFAULT";
      else if (AddressStatus::kDetected == status)
        _value = "DETECTED";
      return *this;
    }
  };
  zui::State<bool> _isPbxVisble = false;
  zui::State<bool> _showTextMessaging = false;
  zui::State<bool> _smsAutoReplyBusinessHoursEnabled = false;
  zui::State<bool> _smsAutoReplyBusinessHoursToggleEnabled = false;
  zui::State<std::string> _smsAutoReplyBusinessHoursMessage;
  zui::State<bool> _smsAutoReplyClosedHoursEnabled = false;
  zui::State<bool> _smsAutoReplyClosedHoursToggleEnabled = false;
  zui::State<std::string> _smsAutoReplyClosedHoursMessage;
  zui::State<bool> _isDirectNumberVisble;
  zui::State<std::vector<zui::any>> _directNumbers;
  zui::State<bool> _hasMainCompanyNumber;  //if has not mian company number will show extension:
  zui::State<bool> _isExtNumberVisble;
  zui::State<std::string> _displayExtNumber;  // if has company number , will show company number#ext.
  zui::State<bool> _isDialingNumberVisble;
  zui::State<std::string> _localDialingNumber;  // conntry code , country_name
  zui::State<bool> _isAreaCodeVisble;
  zui::State<std::string> _areaCode;
  zui::State<bool> _dialingTipVisible;
  EmergAddrStatusProperty _emergAddrStatus = AddressStatus::kNull;
  EmergAddrProperty _emergAddr = std::string("111 S Grand Ave, \nLos Angeles, California 90012, \nUnited States");
  zui::State<std::string> _emergAddrTip;
  zui::State<bool> _emergAddrLoading = true;
  BtnProperty _updateAddress;    // btn,
  BtnProperty _confirmAddress;  // btn
  BtnProperty _manageAddress;  // Personal Location or Addresses , is a link.
  BtnProperty _addAddress;  // btn
  EmergAddrProperty _coordinates;  // just show gray text, may be use text control
  SwitchControl _locationPermission;
  zui::State<std::string> _locationPermissionText;  // location description
  zui::State<std::string> _locationPermissionTip;  // tip text,
  zui::State<bool> _locationHelperVisible = false;  // MAC only
  zui::State<std::string> _locationHelperDesc;
  zui::State<std::string> _locationHelperDL;
  zui::State<bool> _locationHelperDLVisible = false;
  zui::State<bool> _locationHelperDLLoadingVisible = false;
  StringVisibleProperty _locationHelperHelpButton;
  zui::State<bool> _callingPreferenceVisible = false; // MAC only
  zui::State<bool> _hasBlockedItems = false;
  zui::State<std::vector<zui::any>> _blockedItems;
  zui::State<std::vector<zui::any>> _callingPreferences;
  zui::State<bool> _transcriptLangeVisible = true;
  zui::State<int> _transcriptLangeListSelectIndex;
  zui::State<std::list<std::string>> _transcriptLanges;
  zui::State<bool> _translationLangeVisible = true;
  zui::State<int> _translationLangeListSelectIndex;
  zui::State<std::list<std::string>> _translationLanges;
  zui::State<int> _autoAnswerCQPeriodSelectedIndex;
  zui::State<bool> _autoAnswerCQVisible;
  BtnProperty _callControl;
  SwitchControl _launchAppForIncomingCalls;
  zui::State<bool> _editLaunchAppForIncomingCallsEnable;  // edit url  enable ?
  zui::State<std::string> _editLaunchAppForIncomingCalls;  // edit url content
  SwitchControl _hideZRACalls;
  SwitchControl _callOut;
  zui::State<bool> _callOutNumberEnable;
  zui::State<std::vector<zui::any>> _callOutNumber;  // list show all call out number,  under number there are to button (edit / delete).
  zui::State<bool> _videoGreetingVisible = true;
  SwitchControl _videoGreetingToggle;
  BtnProperty _videoGreetingRecord;
  BtnProperty _videoGreetingReview;
  BtnProperty _videoGreetingDelete;
  zui::State<bool> _showPhoneAudioSettings = false;
  zui::State<bool> _hasVoicemailPriorityTopics = true;
  SwitchControl _voicemailPrioritization;    // toggle state.
  SwitchControl _autoStartLiveTranscript;
  BtnProperty _showWebRTCWebview;
  SwitchControl _showFaxInToolbar;
  zui::State<bool> _showDelegation = false;
  zui::State<bool> _showSMSDegation = false;
  zui::State<bool> _enableSMSDelegation = false;
  zui::State<std::vector<zui::any>> _delegates;
  zui::State<bool> _showVisualUpdate = false;
  zui::State<bool> _isOnNewPhoneExperience = false;
  zui::State<bool> _isOnClassicPhoneExperience = false;
  zui::State<bool> _phoneWebVersionAvailable = false;
  zui::State<std::string> _phoneWebVersion;
  zui::State<bool> _showBlocklistManage = false;
  zui::State<bool> _enableBlocklistManage = false;
  zui::State<bool> _enableBlocklistCountryType = false;
  BtnProperty _settingLink;
  BtnProperty _browseBtn = { true,true};
  VoicemailGreetingPolicyAndOp _voicemailPolicyAndOp;
};

ZUIClient_API PhoneSettingData& GetPhoneSettingData();

class ZUIClient_API CSIPPhoneSettingDataModel : public IInitializable
{
public:
  // MAC only
  struct CallPreferenceInfo {
    std::string app_name;
    std::string boudle_id;
    std::string icon;
    bool is_default;
    bool operator==(const CallPreferenceInfo& other) const {
      return app_name == other.app_name
        && boudle_id == other.boudle_id
        && icon == other.icon
        && is_default == other.is_default
        ;
    }
  };
  zui::State<std::vector<zui::any>> _callingPreferences;

  static CSIPPhoneSettingDataModel& GetInstance();
  CSIPPhoneSettingDataModel();
  ~CSIPPhoneSettingDataModel();

  virtual void initializeState() override;

  virtual void initializeStateHandler() override;

public:
  zui::State<bool> _isSipVisble = false;
  zui::State<bool> _sipErrorMsgVisible;
  zui::State<std::string> _sipErrorMsg;

  zui::State<std::string> _sipDomain;
  zui::State<std::string> _sipRegisterServer;
  zui::State<std::string> _sipTransportProtocol;
  zui::State<std::string> _sipProxyServer;
  zui::State<std::string> _sipRegistrationExpiry;
  zui::State<std::string> _sipLastRegistration;
  zui::State<std::string> _sipUserName;
  zui::State<std::string> _sipAuthorizationName;
  zui::State<std::string> _sipUserIdentity;
  zui::State<std::string> _sipVoicemail;
  SwitchControl           _locationPermission;
  BtnProperty _showWebRTCWebview;
};


#ifndef _SETTING_PANEL_SIPPHONE_H_
#define _SETTING_PANEL_SIPPHONE_H_

#include "zUIClient/phone_setting_data.h"

class ZUIClientEx_Internal_API NewSettingPanelSIPPhone : public zui::CustomView<NewSettingPanelSIPPhone>
{
public:
  NewSettingPanelSIPPhone();
  ~NewSettingPanelSIPPhone() = default;

  std::shared_ptr<zui::ViewNode> Build() override;
};


#define SIPPhoneDataModel CSIPPhoneSettingDataModel::GetInstance()

#endif

#ifndef ZUI_DISCLAIMER_IT_H_
#define ZUI_DISCLAIMER_IT_H_

#include "zUIClient/zUI_stdafx.h"
#include "zm_conf_universal_ui/disclaimer/zm_conf_uui_disclaimer_api.h"

class IZUiConsolidatedDisclaimerSink
{
public:
  virtual ~IZUiConsolidatedDisclaimerSink() = default;

  virtual void ShowConsolidatedCustomDisclaimer() {}
  virtual void UpdateConsolidatedCustomDisclaimer(const NS_ZM_CONF_UNIVERSAL_UI::UuiConsolidatedDisclaimerUpdateParam& param) {}
  virtual void CloseConsolidatedCustomDisclaimer() {}
  virtual void ShowConsolidatedDisclaimerCenterAndTop() {}

};

class IZUiStandaloneDisclaimerSink
{
public:
  virtual ~IZUiStandaloneDisclaimerSink() = default;
  virtual void ShowStandaloneCustomDisclaimer(const NS_ZM_CONF_UNIVERSAL_UI::UuiCustomDisclaimerId& id) {}
  virtual void UpdateStandaloneCustomDisclaimer(const NS_ZM_CONF_UNIVERSAL_UI::UuiCustomDisclaimerId& id) {}
  virtual void CloseStandaloneCustomDisclaimer(const NS_ZM_CONF_UNIVERSAL_UI::UuiCustomDisclaimerId& id) {}
  virtual void ShowStandaloneCustomDisclaimerCenterAndTop(const NS_ZM_CONF_UNIVERSAL_UI::UuiCustomDisclaimerId& id) {}
};

class IZuiCustomDisclaimerSink
{
public:
  virtual ~IZuiCustomDisclaimerSink() = default;
  virtual IZUiConsolidatedDisclaimerSink* GetConsolidatedDisclaimerSink() { return nullptr; }
  virtual IZUiStandaloneDisclaimerSink* GetStandaloneDisclaimerSink() { return nullptr; }
};

class IZuiDisclaimerSink
{
public:
  virtual ~IZuiDisclaimerSink() = default;
  virtual IZuiCustomDisclaimerSink* GetCustomDisclaimerSink() { return nullptr; }
};

class ZUIClient_API IZuiStandaloneDisclaimerMgr
{
public:
  virtual ~IZuiStandaloneDisclaimerMgr() = default;
  virtual void SetDisclaimerCheckboxChecked(
      const NS_ZM_CONF_UNIVERSAL_UI::UuiCustomDisclaimerId& id, bool checked) = 0;
};

class IZuiCustomDisclaimerMgr
{
public:
  virtual ~IZuiCustomDisclaimerMgr() = default;
  virtual IZuiStandaloneDisclaimerMgr* GetStandaloneDisclaimerMgr() { return nullptr; }
};

class ZUIClient_API IZuiDisclaimerMgr
{
public:
  virtual ~IZuiDisclaimerMgr() = default;
  // The sink is non-owning. Call SetSink(nullptr) before destroying the sink.
  virtual void SetSink(IZuiDisclaimerSink* sink) = 0;
  virtual IZuiCustomDisclaimerMgr* GetCustomDisclaimerMgr() { return nullptr; }
};

#endif // ZUI_DISCLAIMER_IT_H_

#ifndef ZUI_MEETING_LANGUAGE_IT_H
#define ZUI_MEETING_LANGUAGE_IT_H

#ifdef _WIN32
#include "zUIClient/zUI_stdafx.h"
#elif defined __MACOS__
#import <zUIClient/zUI_stdafx.h>
#else
#include "zUI_stdafx.h"
#endif
#include "zm_conf_universal_ui/zm_conf_uui_cc_interface.h"
#include <list>
#include <string>
#include <vector>
#include "zVideoApp/CmmLTTAPI.h"

class ZUIClient_API IZUIMeetingLanguageMgr
{
public:
  virtual ~IZUIMeetingLanguageMgr() = default;

  virtual void ShowTranslationLanguageSelectorDialog(
      NS_ZM_CONF_UNIVERSAL_UI::UuiTranslationPromptEntry entry) = 0;
  virtual void CloseLanguageSelectorDialogs() = 0;

  // Optional lifecycle/visibility hooks used by the minimal-package setting
  // manager. Default implementations keep older providers source-compatible
  // while the concrete implementation lives in zUIClientEx.
  virtual void HideSpeakingLanguageUpdateDialogIfNeeded() {}
  virtual void RefreshLanguageSelectorDialogsVisibility() {}
  virtual void HideTranslationLanguageSelectorDialog() {}
  virtual void ShowSpeakingLanguageUpdateDialog(
      const std::list<std::string>& /*speaking_options*/,
      const std::vector<LTT::LTTLanguage>& /*speaking_language_ids*/,
      int /*selected_index*/,
      int /*previous_index*/) {}
};

#endif // ZUI_MEETING_LANGUAGE_IT_H

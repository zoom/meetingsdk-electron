#ifndef ZUI_JSON_DIALOG_H
#define ZUI_JSON_DIALOG_H

#include <functional>
#include <memory>
#include <string>

namespace zui { class View; }

#if defined(_WIN32)
#if defined(ZUI_JSON_DIALOG_IMPLEMENTATION)
#define ZUI_JSON_DIALOG_API __declspec(dllexport)
#else
#define ZUI_JSON_DIALOG_API __declspec(dllimport)
#endif
#else
#define ZUI_JSON_DIALOG_API __attribute__((visibility("default")))
#endif

namespace zui_json_dialog {

struct Result {
  std::string dialog_id;
  std::string delivery_id;
  std::string reason;
  std::string button_id;
  std::string action;
};

// All methods, view callbacks, and host callbacks must run on the UI thread.
// The host owns the window, keyboard handling, action authorization/execution,
// delivery deduplication, and the dialog instance until dismissal is complete.
// Present must not invoke a dialog callback before returning. Dismiss must defer
// window destruction until the current ZUI event has finished. The host must
// remain alive through Dismiss and OnResult and call Close before teardown.
class Host {
public:
  virtual ~Host() = default;
  virtual bool Present(const std::shared_ptr<zui::View>& view,
                       const std::string& title,
                       bool cancelable,
                       const std::string& default_button_id) = 0;
  virtual void Dismiss() = 0;
  virtual void OnResult(const Result& result) = 0;
};

class Dialog {
public:
  virtual ~Dialog() = default;
  // host must outlive this instance and callbacks. Rejects a second active show.
  virtual bool Show(const std::string& json, Host* host, std::string* error) = 0;
  // Host invokes these for Enter and user-initiated window dismissal.
  virtual void ActivateDefault() = 0;
  virtual void Cancel() = 0;
  virtual void HostDestroyed() = 0;
  virtual void Close() = 0;
};

ZUI_JSON_DIALOG_API std::shared_ptr<Dialog> CreateJsonDialog();

}  // namespace zui_json_dialog
#undef ZUI_JSON_DIALOG_API
#endif

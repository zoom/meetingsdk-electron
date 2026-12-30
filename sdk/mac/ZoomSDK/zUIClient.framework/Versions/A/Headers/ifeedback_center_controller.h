#ifndef IFEEDBACK_CENTER_CONTROLLER_H
#define IFEEDBACK_CENTER_CONTROLLER_H

#include "zUI_stdafx.h"
#include "zUI/view.h"
#include <memory>
#include <functional>
#include <string>
#include <vector>

class ZUIClient_API IFeedbackCenterController
{
public:
  using DiagnosticHandler = std::function<void(const std::string&)>;
  using BackHandler = std::function<void()>;
  using AttachmentPickerCompletion = std::function<void(const std::vector<std::string>&)>;
  using AttachmentPickerHandler = std::function<void(AttachmentPickerCompletion)>;
  virtual ~IFeedbackCenterController() = default;
  virtual std::shared_ptr<zui::View> GetView() = 0;
  virtual void LoadReports() = 0;
  virtual void Reset() = 0;
  // Main-thread callback containing only redacted metadata; cleared by Reset.
  virtual void SetDiagnosticHandler(DiagnosticHandler handler) = 0;
  // Return from the list to its native host. Cleared by Reset.
  virtual void SetBackHandler(BackHandler handler) = 0;
  // Main-thread picker; return an empty collection on cancel. Cleared by Reset.
  virtual void SetAttachmentPicker(AttachmentPickerHandler handler) = 0;
};

#endif // IFEEDBACK_CENTER_CONTROLLER_H

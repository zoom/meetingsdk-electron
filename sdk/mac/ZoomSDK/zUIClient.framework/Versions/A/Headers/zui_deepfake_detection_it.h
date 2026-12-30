#ifndef ZUI_DEEPFAKE_DETECTION_IT_H_
#define ZUI_DEEPFAKE_DETECTION_IT_H_

#ifdef _WIN32
#include "zUI/view.h"
#include "zUIClient/zUI_stdafx.h"
#elif defined __MACOS__
#import <zUI/view.h>
#import <zUIClient/zUI_stdafx.h>
#else
#include "view.h"
#include "zUI_stdafx.h"
#endif

#include <memory>
#include "zVideoApp/Confdef.h"

class IZUIDeepfakeDetectionSink
{
public:
  virtual ~IZUIDeepfakeDetectionSink() = default;

  virtual void OnClose() {}
  virtual void OnPopInOut() {}
  virtual void OnPanelContentUpdated() {}
};

class ZUIClient_API IZUIDeepfakeDetectionMgr
{
public:
  virtual ~IZUIDeepfakeDetectionMgr() = default;

  virtual void InitDataState() {}
  virtual std::shared_ptr<zui::View> GetDeepfakeDetectionView() { return nullptr; }
  virtual void SetSink(IZUIDeepfakeDetectionSink* sink) { (void)sink; }
  virtual void SetPopInOutBtnVisible(bool visible) { (void)visible; }
  virtual void SetPanelDockState(bool is_docked) { (void)is_docked; }
};

#endif

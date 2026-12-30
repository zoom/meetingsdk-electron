#pragma once

#include "view.h"
#include "model/model.h"
#include <string>
#include <functional>

namespace zui {

class ZUI_API SplitButton 
  : public View {
public:
  enum class Type {
    Primary,
    Secondary
  };

  enum class Size {
    Large,
    Medium,
    Small
  };

  // Constructor
  explicit SplitButton(const Bind<std::string>& label);

  // Configuration methods (fluent interface)
  SplitButton& type(const Bind<Type>& buttonType);
  SplitButton& buttonSize(const Bind<Size>& buttonSize);
  
  // Event callbacks
  SplitButton& onMainClick(std::function<void()> callback);
  SplitButton& onDropdownClick(std::function<void()> callback);
};


} // namespace zui


#pragma once

#include <functional>
#include <memory>
#include <vector>
#include <string>
#include <list>
#include "view.h"
#include "types.h"

namespace zui
{
  class ZUI_API FileUploader : public View
  {
  public:
    enum class Type{
      kBasic,
      kDragAndDrop,
      kSingleFile
    };
  
    FileUploader();
    ~FileUploader() = default;

    FileUploader& type(const Type& type);
    FileUploader& filters(const Bind<std::list<std::string>>& filter);
    FileUploader& limitSize(const Bind<int>& limitSize); //in MB
    FileUploader& text(const Bind<std::string>& text);
    FileUploader& promptText(const Bind<std::string>& promptText);
    FileUploader& onSelect(const std::function<void(const std::string& filePath)>& onSelectFinished);
  };


}

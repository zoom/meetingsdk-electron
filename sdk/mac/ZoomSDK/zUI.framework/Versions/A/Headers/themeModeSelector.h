#pragma once

#include "zui_data_define.h"
#include <functional>
#include "view.h"

namespace zui
{
	class ZUI_API ThemeModeSelector
		: public View
	{
	public:

    enum class ThemeMode
    {
      kClassic,
      kBloom,
      kAgave,
      kRose
    };

    enum class ColorMode
    {
      kDarkMode,
      kLightMode
    };

		ThemeModeSelector();

		virtual ~ThemeModeSelector() = default;

		ThemeModeSelector& themeMode(const Bind<ThemeMode>& themeMode);

    ThemeModeSelector& colorMode(const Bind<ColorMode>& colorMode);
	};

}

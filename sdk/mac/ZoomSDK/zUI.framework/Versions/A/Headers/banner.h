/**
 * @file banner.h
 * @brief Banner component for prominent messages
 * 
 * Provides banner functionality for displaying important information.
 */

#pragma once

#include <functional>
#include <memory>
#include "view.h"
#include "zui_data_define.h"

namespace zui
{
	/**
	 * @class Banner
	 * @brief A prominent message component for important information.
	 * @ingroup controls_feedback
	 */
	class ZUI_API Banner : public View
	{
	public:
		enum class Sentiments
		{
			kInformation,
			kSuccess,
			kWarning,
			kError,
		};

		explicit Banner(const Bind<std::string>& message);

		virtual ~Banner() = default;

		Banner& sentiment(Sentiments sentiment);

		Banner& sentimentInformation();
		Banner& sentimentSuccess();
		Banner& sentimentWarning();
		Banner& sentimentError();

		Banner& label(const Bind<std::string>& label);

		Banner& closeButton(std::function<void()> callback);
	};


}

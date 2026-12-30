/**
 * @file selective_card.h
 * @brief Option control component
 * 
 * Provides option selection functionality for selectable blocks.
 */

#ifndef _ZUI_SELECTIVECARD_H_
#define _ZUI_SELECTIVECARD_H_

#include "view.h"

namespace zui
{

	/**
	 * @class SelectiveCard
	 * @brief A selectable option component for choice selection.
	 * @ingroup controls_input
	 */
	class ZUI_API SelectiveCard : public View
	{
	public:
    explicit SelectiveCard(int value);
		virtual ~SelectiveCard() = default;

    SelectiveCard& normalimage(const Bind<std::string>& image);
    SelectiveCard& selectedimage(const Bind<std::string>& image);
    SelectiveCard& foreimage(const Bind<std::string>& image);

    SelectiveCard& imageSize(float width, float height);

    SelectiveCard& showSelectedFrame(bool enabled);
    SelectiveCard& selectedFrameWidth(float value);
    SelectiveCard& selectedFrameRadius(float value);

    SelectiveCard& groupValue(const Bind<int>& groupValue);

    SelectiveCard& fillImage(const Bind<std::string>& fillImage);
    SelectiveCard& fillColor(const Bind<std::string>& fillColor);
    SelectiveCard& onClick(std::function<bool()> callback);

    SelectiveCard& groupName(const std::string& groupName);
	};


}

#endif // _ZUI_SELECTIVECARD_H_

/**
 * @file horizontal_stack.h
 * @brief Horizontal stack layout component
 * 
 * Arranges child views horizontally in a stack layout.
 */

#pragma once

#include "container.h"
#include "zui_data_define.h"

// forward declaration
namespace zui
{
	/**
	* @class HorizontalStack
	* @ingroup controls_layout
	* @brief A container that lays out its children in a horizontal line.
	*/
	class ZUI_API HorizontalStack : public Container
	{
	public:
		HorizontalStack();
		static HorizontalStack FromViews(std::initializer_list<View> views);
		HorizontalStack(const View& view1);
		HorizontalStack(const View& view1, const View& view2);
		HorizontalStack(const View& view1, const View& view2, const View& view3);
		HorizontalStack(const View& view1, const View& view2, const View& view3, const View& view4);
		HorizontalStack(const View& view1, const View& view2, const View& view3, const View& view4, const View& view5);
		HorizontalStack(const View& view1, const View& view2, const View& view3, const View& view4, const View& view5, const View& view6);
		HorizontalStack(const View& view1, const View& view2, const View& view3, const View& view4, const View& view5, const View& view6, const View& view7);
		HorizontalStack(const View& view1, const View& view2, const View& view3, const View& view4, const View& view5, const View& view6, const View& view7, const View& view8);

	public:
		/// @brief Virtual destructor of the HorizontalStack class.
		virtual ~HorizontalStack() = default;

		std::shared_ptr<ViewNode> BuildStack();

	};
}

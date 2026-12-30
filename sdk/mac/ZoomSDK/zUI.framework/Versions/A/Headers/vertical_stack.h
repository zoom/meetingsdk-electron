/**
 * @file vertical_stack.h
 * @brief Vertical stack container component
 * 
 * Arranges child views vertically in a stack layout.
 */

#ifndef _ZUI_VERTICAL_STACK_H_
#define _ZUI_VERTICAL_STACK_H_

#include "container.h"

namespace zui
{
	/**
	 * @class VerticalStack
	 * @ingroup controls_layout
	 * @brief A container that lays out its children vertically.
		 */
	class ZUI_API VerticalStack : public Container
	{
	public:
		VerticalStack();
		static VerticalStack FromViews(std::initializer_list<View> views);
		VerticalStack(const View& view1);
		VerticalStack(const View& view1, const View& view2);
		VerticalStack(const View& view1, const View& view2, const View& view3);
		VerticalStack(const View& view1, const View& view2, const View& view3, const View& view4);
		VerticalStack(const View& view1, const View& view2, const View& view3, const View& view4, const View& view5);
		VerticalStack(const View& view1, const View& view2, const View& view3, const View& view4, const View& view5, const View& view6);
		VerticalStack(const View& view1, const View& view2, const View& view3, const View& view4, const View& view5, const View& view6, const View& view7);
		VerticalStack(const View& view1, const View& view2, const View& view3, const View& view4, const View& view5, const View& view6, const View& view7, const View& view8);

		virtual ~VerticalStack() = default;

		std::shared_ptr<ViewNode> BuildStack();
	};
}

#endif // VERTICAL_STACK_H


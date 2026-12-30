/**
 * @file multiselect_dropdown.h
 * @brief Multi-select dropdown control.
 */

#pragma once

#include <set>
#include <string>
#include <vector>

#include "view.h"
#include "zui_data_define.h"
#include "dropdown.h"

namespace zui
{
	/**
	 * @class MultiSelectDropdown
	 * @brief A dropdown that allows selecting multiple options simultaneously.
	 *
	 * Each option is rendered with a checkbox; the set of currently checked
	 * indices is exposed via a caller-owned @ref Bind.
	 *
	 * @example
	 * @code
	 * Bind<std::set<int>> selected({0, 2});
	 * Bind<std::vector<std::string>> options({"News", "Sports", "Tech", "Travel"});
	 * MultiSelectDropdown()
	 *   .label("Categories")
	 *   .option(options)
	 *   .selectedIndices(selected)
	 *   .size(Dropdown::Size::kMedium);
	 * @endcode
	 */
	class ZUI_API MultiSelectDropdown : public View
	{
	public:
		MultiSelectDropdown();

		virtual ~MultiSelectDropdown() = default;

		MultiSelectDropdown& label(const Bind<std::string>& label);

		MultiSelectDropdown& unselectedTip(const Bind<std::string>& tip);

		MultiSelectDropdown& option(const Bind<std::vector<std::string>>& options);

		MultiSelectDropdown& size(const Dropdown::Size& size);

		/**
		 * @brief Sets the bound set of selected option indices.
		 *
		 * The bound set is the source of truth for which options are checked.
		 * Out-of-range indices are ignored. The caller owns the bound value's
		 * lifetime.
		 */
		MultiSelectDropdown& selectedIndices(const Bind<std::set<int>>& indices);

		MultiSelectDropdown& fullDisplay();

		MultiSelectDropdown& disableFullDisplay();
	};


} // namespace zui

/**
 * @file notifier.h
 * @brief Notifier component for count indicators
 * 
 * Provides notifier functionality for displaying count badges and indicators.
 */

#pragma once

#include <memory>
#include "zui_data_define.h"
#include "view.h"

namespace zui
{
    /**
     * @class Notifier
     * @brief A notification indicator component for counts and alerts.
     * @ingroup controls_feedback
     */
    class ZUI_API Notifier : public View
    {
    public:
      enum class Type
      {
        kDot,
        kCounterRed,
        kCounterRedInverse,
        kCounterBlue,
      };

      enum class Size
      {
        kDefault,
        kSmall,
        kLarge,
        kXLarge
      };

    public:
        /// @brief Construct a new Avatar View
        Notifier();

        /// @brief Virtual destructor of the Badge class.
        virtual ~Notifier() = default;

        Notifier &type(const Bind<Notifier::Type> &type);

        Notifier &size(const Bind<Notifier::Size>& size);

        /**
         * @brief Define the count displayed in the notifier.
         *
         * @param[in] count The label displayed in the badge.
         * @todo Change count to label to follow the naming convention.
         */
        Notifier &count(const Bind<unsigned int>& count);
    };


}

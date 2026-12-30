#pragma once

#include <functional>
#include <memory>
#include "view.h"
#include "zui_data_define.h"

namespace zui
{
	/**
	 * @class AvatarGroup
	 * @brief A view component that displays a group of user profile images, initials, or fallback icons.
	 * @ingroup controls_media
	 * 
	 * The AvatarGroup component is used to represent a group of users or entities in the interface. It supports:
	 * - Profile images
	 * - User initials as fallback
	 * - Custom background colors
	 * - Multiple size options
	 * - Interactive events (click)
	 * 
	 * @example
	 * @code
	 * // Basic avatar with image
	 * AvatarGroup(Avatar().name("John Doe").image("user-profile.jpg"), Avatar().name("Jane Doe").image("user-profile.jpg"))
	 *   .avatarSize(Avatar::Size::kSize40);
	 *
	 * @endcode
	 */
	class ZUI_API AvatarGroup
		: public View
	{
	public:
    struct AvatarData 
    {
      std::string image;
      std::string name;
      unsigned int bgColor = 0xff2DBEFF; ///< Background color in ARGB (0xAARRGGBB) format.

      bool operator==(const AvatarData& other) const {
        return image == other.image && name == other.name && bgColor == other.bgColor;
      }
    };

		/**
		 * @enum Size
		 * @brief Defines the available sizes for the AvatarGroup
		 */
		enum class Size
		{
			kSize20,  ///< 20x20 pixels (tag size)
			kSize24,  ///< 24x24 pixels (default size)
			kSize32,  ///< 32x32 pixels
			kSize40,  ///< 40x40 pixels
		};

	public:
    /**
     * @brief Constructs an AvatarGroup with multiple avatar views
     * @tparam Views Template parameter pack for View objects
     * @param views Variable number of avatar objects to include in the AvatarGroup content
     */
    AvatarGroup(std::initializer_list<View> views = {})
      : View(View::Type::AvatarGroup, [this]() {
          return (this)->BuildAvatarGroup();
      })
    {
      for (const auto& view : views)
        AddAvatarView(view.GetViewNode());
    }

		/// @brief Virtual destructor
		virtual ~AvatarGroup() = default;

		/// @brief Builds the view node for this AvatarGroup
		std::shared_ptr<ViewNode> BuildAvatarGroup();

		/**
		 * @brief Sets the avatar size
		 * @param size The size of the avatars in this avatarGroup
		 * @return Reference to this AvatarGroup for method chaining
		 */
    AvatarGroup& avatarSize(const Bind<Size>& size);
    
    /**
     * @brief Sets the max number of avatars shown
     * @param max The max number of avatars shown in this avatarGroup
     * @return Reference to this AvatarGroup for method chaining
     */
    AvatarGroup& maxShown(const Bind<int>& max);
    
    AvatarGroup& avatarData(const Bind<std::vector<AvatarData>>& data);

    AvatarGroup& count(const Bind<int>& number);
  private:
    /// @brief Internal method to add child avatar view nodes
    void AddAvatarView(std::shared_ptr<ViewNode> viewNode);
	};


}

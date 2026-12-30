#ifndef _ZUI_MENU_H_
#define _ZUI_MENU_H_

#include <memory>
#include <vector>
#include "view.h"

namespace zui
{
  class ZUI_API MenuItem : public View
  {
  public:
    MenuItem();
    virtual ~MenuItem() = default;
        
    MenuItem& leadingIcon(const Bind<std::string>& icon);
    MenuItem& trailingIcon(const Bind<std::string>& icon);
    MenuItem& label(const Bind<std::string>& label);
    MenuItem& check(const Bind<bool>& check);
    MenuItem& onClick(std::function<void()> callback);
  };

  // Restricts menu child lists to the same supported view types as the former
  // IsMenuArg-constrained variadic API, without instantiating a pack per arity.
  class ZUI_API MenuArg
  {
  public:
    MenuArg(const Menu& view);
    MenuArg(const MenuItem& view);
    MenuArg(const MenuSection& view);
    MenuArg(const MenuDivider& view);

  private:
    friend class Menu;
    friend class MenuSection;
    friend class View;
    std::shared_ptr<ViewNode> node_;
  };

  class ZUI_API MenuSection : public View
  {
  public:
      MenuSection(std::initializer_list<MenuArg> views = {}) : View(View::Type::MenuSection, [this]() {
        return (this)->BuildMenuSection();
    })
    {
      for (const auto& view : views)
        AddChildView(view.node_);
    }
    virtual ~MenuSection() = default;

    std::shared_ptr<ViewNode> BuildMenuSection();
    MenuSection& label(const Bind<std::string>& label);

  private:
    void AddChildView(std::shared_ptr<ViewNode> child);
  };

  class ZUI_API MenuDivider : public View
  {
  public:
    MenuDivider();
    virtual ~MenuDivider() = default;

    std::shared_ptr<ViewNode> BuildMenuDivider();
  };

	class ZUI_API Menu : public View
	{
	public:
    Menu(std::initializer_list<MenuArg> views = {}) : View(View::Type::Menu, [this]() {
      return (this)->BuildMenu();
  })
    {
      for (const auto& view : views)
        AddChildView(view.node_);
    }
		virtual ~Menu() = default;

    std::shared_ptr<ViewNode> BuildMenu();

    Menu& leadingIcon(const Bind<std::string>& icon);
    Menu& trailingIcon(const Bind<std::string>& icon);
    Menu& label(const Bind<std::string>& label);

  private:
    void AddChildView(std::shared_ptr<ViewNode> child);
	};


}

#endif

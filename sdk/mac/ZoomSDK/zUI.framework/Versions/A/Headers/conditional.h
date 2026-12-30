/**
 * @file conditional.h
 * @brief Conditional logic components
 * @ingroup zui_logic_views
 * 
 * Provides conditional rendering functionality for dynamic UI logic.
 */

#pragma once

#include <memory>
#include <vector>
#include "view.h"
#include "zui_data_define.h"

// forward declaration
namespace zui
{
#define ZUI_DECLARE_FIXED_VIEW_METHOD_OVERLOADS(ClassName, MethodName) \
    ClassName& MethodName(const View& v1) { return MethodName(std::initializer_list<View>{v1}); } \
    ClassName& MethodName(const View& v1, const View& v2) { return MethodName(std::initializer_list<View>{v1, v2}); } \
    ClassName& MethodName(const View& v1, const View& v2, const View& v3) { return MethodName(std::initializer_list<View>{v1, v2, v3}); } \
    ClassName& MethodName(const View& v1, const View& v2, const View& v3, const View& v4) { return MethodName(std::initializer_list<View>{v1, v2, v3, v4}); } \
    ClassName& MethodName(const View& v1, const View& v2, const View& v3, const View& v4, const View& v5) { return MethodName(std::initializer_list<View>{v1, v2, v3, v4, v5}); } \
    ClassName& MethodName(const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6) { return MethodName(std::initializer_list<View>{v1, v2, v3, v4, v5, v6}); } \
    ClassName& MethodName(const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6, const View& v7) { return MethodName(std::initializer_list<View>{v1, v2, v3, v4, v5, v6, v7}); } \
    ClassName& MethodName(const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6, const View& v7, const View& v8) { return MethodName(std::initializer_list<View>{v1, v2, v3, v4, v5, v6, v7, v8}); }

#define ZUI_DECLARE_FIXED_WHEN_CTOR_OVERLOADS(ClassName) \
    explicit ClassName(int val, const View& v1) : ClassName(val, std::initializer_list<View>{v1}) {} \
    ClassName(int val, const View& v1, const View& v2) : ClassName(val, std::initializer_list<View>{v1, v2}) {} \
    ClassName(int val, const View& v1, const View& v2, const View& v3) : ClassName(val, std::initializer_list<View>{v1, v2, v3}) {} \
    ClassName(int val, const View& v1, const View& v2, const View& v3, const View& v4) : ClassName(val, std::initializer_list<View>{v1, v2, v3, v4}) {} \
    ClassName(int val, const View& v1, const View& v2, const View& v3, const View& v4, const View& v5) : ClassName(val, std::initializer_list<View>{v1, v2, v3, v4, v5}) {} \
    ClassName(int val, const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6) : ClassName(val, std::initializer_list<View>{v1, v2, v3, v4, v5, v6}) {} \
    ClassName(int val, const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6, const View& v7) : ClassName(val, std::initializer_list<View>{v1, v2, v3, v4, v5, v6, v7}) {} \
    ClassName(int val, const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6, const View& v7, const View& v8) : ClassName(val, std::initializer_list<View>{v1, v2, v3, v4, v5, v6, v7, v8}) {}
  
  /**
   * @class Conditional
   * @brief A view component that conditionally renders its child views based on a boolean condition.
   * @ingroup controls_logic
   * 
   * The Conditional component allows for dynamic UI rendering based on boolean conditions. It supports:
   * - Two separate view sets for true and false conditions
   * - Multiple child views in each condition
   * - Dynamic updates when the condition changes
   * 
   * @example
   * @code
   * // Basic conditional rendering
   * Conditional(isLoggedIn)
   *   .IfTrue(WelcomeMessage())
   *   .IfFalse(LoginButton());
   * 
   * // Multiple views in conditions
   * Conditional(hasError)
   *   .IfTrue(ErrorMessage(), RetryButton())
   *   .IfFalse(SuccessMessage());
   * @endcode
   */
  class ZUI_API Conditional : public View
  {
  public:
    /**
     * @brief Constructs a new Conditional object
     * @param condition The boolean condition that determines which views to render
     */
    Conditional(const Bind<bool>& condition);

    /// @brief Virtual destructor
    virtual ~Conditional() = default;

    /**
     * @brief Sets the child views to be rendered when the condition is true
     * @tparam Views Variadic template parameter for multiple view types
     * @param views The views to render when condition is true
     * @return Reference to this conditional for method chaining
     */
    Conditional& IfTrue(std::initializer_list<View> views)
    {
      for (auto view : views)
        AddIfTrueView(view.GetViewNode());
      return *this;
    }
    ZUI_DECLARE_FIXED_VIEW_METHOD_OVERLOADS(Conditional, IfTrue)

    /**
     * @brief Sets the child views to be rendered when the condition is false
     * @tparam Views Variadic template parameter for multiple view types
     * @param views The views to render when condition is false
     * @return Reference to this conditional for method chaining
     */
    Conditional& IfFalse(std::initializer_list<View> views)
    {
      for (auto view : views)
        AddIfFalseView(view.GetViewNode());
      return *this;
    }
    ZUI_DECLARE_FIXED_VIEW_METHOD_OVERLOADS(Conditional, IfFalse)

  protected:
    /**
     * @brief Adds a view node to the true condition set
     * @param viewNode The view node to add
     */
    void AddIfTrueView(std::shared_ptr<ViewNode> viewNode);

    /**
     * @brief Adds a view node to the false condition set
     * @param viewNode The view node to add
     */
    void AddIfFalseView(std::shared_ptr<ViewNode> viewNode);
  };

  /**
   * @class MultiConditional
   * @brief A view component for handling multiple conditional states.
   * @ingroup zui_logic_views
   */
  class ZUI_API MultiConditional : public View
  {
  public:
    MultiConditional(const Bind<int>& multiCondition);

    virtual ~MultiConditional() = default;

    /**
    * @brief Set Child views in different valid conditions
    * @param[in] val
    * @param[in] views
    */
    MultiConditional& When(int val, std::initializer_list<View> views)
    {
      for (auto view : views)
        AddConditionValidView(val, view.GetViewNode());

      return *this;
    }
    MultiConditional& When(int val, const View& v1) { return When(val, std::initializer_list<View>{v1}); }
    MultiConditional& When(int val, const View& v1, const View& v2) { return When(val, std::initializer_list<View>{v1, v2}); }
    MultiConditional& When(int val, const View& v1, const View& v2, const View& v3) { return When(val, std::initializer_list<View>{v1, v2, v3}); }
    MultiConditional& When(int val, const View& v1, const View& v2, const View& v3, const View& v4) { return When(val, std::initializer_list<View>{v1, v2, v3, v4}); }
    MultiConditional& When(int val, const View& v1, const View& v2, const View& v3, const View& v4, const View& v5) { return When(val, std::initializer_list<View>{v1, v2, v3, v4, v5}); }
    MultiConditional& When(int val, const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6) { return When(val, std::initializer_list<View>{v1, v2, v3, v4, v5, v6}); }
    MultiConditional& When(int val, const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6, const View& v7) { return When(val, std::initializer_list<View>{v1, v2, v3, v4, v5, v6, v7}); }
    MultiConditional& When(int val, const View& v1, const View& v2, const View& v3, const View& v4, const View& v5, const View& v6, const View& v7, const View& v8) { return When(val, std::initializer_list<View>{v1, v2, v3, v4, v5, v6, v7, v8}); }

    /**
    * @brief Set default Child views if all conditions are false
    * @param[in] views The views to render when all conditions are false
    */
    MultiConditional& Otherwise(std::initializer_list<View> views)
    {
      for (auto view : views)
        AddConditionInvalidView(view.GetViewNode());

      return *this;
    }
    ZUI_DECLARE_FIXED_VIEW_METHOD_OVERLOADS(MultiConditional, Otherwise)

  protected:
    
    void AddConditionValidView(int val, std::shared_ptr<ViewNode> viewNode);
    void AddConditionInvalidView(std::shared_ptr<ViewNode> viewNode);
  };


#undef ZUI_DECLARE_FIXED_VIEW_METHOD_OVERLOADS
#undef ZUI_DECLARE_FIXED_WHEN_CTOR_OVERLOADS

}


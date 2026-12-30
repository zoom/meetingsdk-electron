/**
 * @file grid.h
 * @brief Grid layout component
 *
 * Arranges child views in a grid layout
 */

#pragma once

#include "container.h"
#include "helper.h"
#include "grid_row.h"
#include "divider.h"
#include "zui_data_define.h"

namespace zui
{
  class GridChild
  {
  public:
    GridChild(const GridRow& row) : node_(row.GetViewNode()) {}
    GridChild(const Divider& divider) : node_(divider.GetViewNode()) {}

  private:
    friend class Grid;
    std::shared_ptr<ViewNode> node_;
  };

  /**
  * @class Grid
  * @ingroup controls_layout
  * @brief A container that lays out its children in a grid pattern. Accepts GridRow and Divider objects.
  */
  class ZUI_API Grid : public Container
  {
  public:
    // Grid only accepts GridRow and Divider children, represented by GridChild
    // to preserve that constraint without a template pack.
    Grid(std::initializer_list<GridChild> children = {})
        : Container(View::Type::Grid, [this]() {
            return (this)->BuildGrid();
          })
    {
      for (const auto& child : children)
        AddChildView(child.node_);
    }
    
  public:
    virtual ~Grid() = default;

    Grid& horizontalSpacing(float spacing);
    Grid& verticalSpacing(float spacing);

  private:
    std::shared_ptr<ViewNode> BuildGrid();

	};
}

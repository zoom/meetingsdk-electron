#ifndef ZUI_TOP_RIGHT_CARD_IT_H_
#define ZUI_TOP_RIGHT_CARD_IT_H_

// Physical-pixel placement query for a ZUI card in the top-right corner.
// ZUI fills width/height; native fills x/y and sets filled.
struct TopRightCardPlacementQuery {
  int width = 0;
  int height = 0;
  int x = 0;
  int y = 0;
  bool filled = false;
};

// Implemented by meeting native (CMeetingScreenToastMgr). ZUI fires these.
class IZUITopRightCardPlacementSink {
public:
  virtual ~IZUITopRightCardPlacementSink() = default;
  virtual void OnQueryTopRightCardPlacement(TopRightCardPlacementQuery& query) = 0;
  virtual void OnTopRightCardOccupancyChanged(bool visible, int dlg_bottom, int dlg_right) = 0;
};

// Implemented by any ZUI owner of a top-right card (e.g. CDeepfakeDetectionMgr).
// Native fires this when the VA occupant moves or hides, which is the occupant
// change that can require a card to be re-placed. A card reports its own
// visibility and rect via NotifyTopRightCardOccupancy.
class IZUITopRightCardRelayoutSink {
public:
  virtual ~IZUITopRightCardRelayoutSink() = default;
  virtual void OnTopRightCardRelayout() = 0;
};

#endif

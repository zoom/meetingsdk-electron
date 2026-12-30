//
//  ZMToolBarComponent.h
//  zVideoUI
//
//  Created by martin.yu on 2021/3/12.
//  Copyright © 2021 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMMenuItem.h>
#import <zVideoUIBridge/ZMToolbarButton.h>
#import <zVideoUIBridge/ZMFitToolbarButton.h>
#import <zVideoUIBridge/ZMMenu.h>
#import <zVideoUIBridge/ZMMTTheme.h>
#import <zVideoUIBridge/ZMMTToolbarDefinations.h>
#import <zVideoUIBridge/ZMMTToolbarConstants.h>
#import <zVideoUIBridge/ZMToolbarMoreMenuItemData.h>
#ifdef __cplusplus
#import <zm_conf_universal_ui/zm_conf_uui_toolbar_interface.h>
#endif

NS_ASSUME_NONNULL_BEGIN

@interface ZMMenuItem(ZMToolBarComponent)
#ifdef __cplusplus
@property (nonatomic, assign) UuiEventLocation eventLocation;
@property (nonatomic, assign) UuiEventTrackType eventTrackType;
#endif
@end

@class ZMToolBarComponent, ZMMenuItem;

@protocol ZMToolBarComponentDelegate <NSObject>
@optional
- (void)component:(ZMToolBarComponent *)component willHandleMenuItemAction:(id<ZMMenuItemProtocol>)sender;
- (void)component:(ZMToolBarComponent *)component didHandleMenuItemAction:(id<ZMMenuItemProtocol>)sender;
- (void)component:(ZMToolBarComponent *)component didHandleMenuItemDataAction:(ZMToolbarMoreMenuItemData *)sender;

- (__kindof NSView *)menuTargetView:(ZMToolBarComponent *)component;

- (void)optionMenuWillShow:(ZMToolBarComponent *)component;
- (void)optionMenuDidShow:(ZMToolBarComponent *)component;
- (void)optionMenuWillClose:(ZMToolBarComponent *)component;
- (void)optionMenuDidClose:(ZMToolBarComponent *)component;

- (void)relayoutComponents;

- (void)badgeDidUpdate:(ZMToolBarComponent *)component;

/// Drag & Drop
- (BOOL)component:(ZMToolBarComponent *)component canBeDragged:(id)sender;
- (BOOL)component:(ZMToolBarComponent *)component sender:(id)sender mouseDragged:(NSEvent *)event;
- (BOOL)component:(ZMToolBarComponent *)component sender:(id)sender touchDraggedWithGesture:(NSPanGestureRecognizer *)gesture;
- (BOOL)component:(ZMToolBarComponent *)component moveLeft:(id)sender;
- (BOOL)component:(ZMToolBarComponent *)component moveUp:(id)sender;
- (BOOL)component:(ZMToolBarComponent *)component moveDown:(id)sender;
- (BOOL)component:(ZMToolBarComponent *)component moveRight:(id)sender;

/// Pin
- (void)tryToPinComponentToToolbar:(ZMToolBarComponent *)component menuItem:(nullable ZMMenuItem *)menuItem;
- (void)tryToPinComponentToToolbar:(ZMToolBarComponent *)component itemData:(nullable ZMToolbarMoreMenuItemData *)itemData;

/// Remove From Toolbar
- (void)removeComponentFromToolbar:(ZMToolBarComponent *)component menuItem:(nullable ZMMenuItem *)menuItem;

///
- (BOOL)isPreferredComponent:(ZMToolBarComponent *)component;

/// Update
- (void)componentDidUpdateUI:(ZMToolBarComponent *)component;
- (void)componentViewVisibilityDidChange:(ZMToolBarComponent *)component;

/// Fit-specific window ownership stays with the Fit host.  Keeping these
/// callbacks on the component delegate lets the base component live outside
/// VideoUI without reaching into ZPConfUIMgr / ZMFitMgr directly.
- (void)componentRequestHideFitToolbar:(ZMToolBarComponent *)component;
- (void)componentRequestMakeFitToolbarKey:(ZMToolBarComponent *)component;
- (void)componentFitButtonWillStartDrag:(ZMToolBarComponent *)component screenPoint:(NSPoint)screenPoint;
- (void)componentFitButtonIsDragging:(ZMToolBarComponent *)component screenPoint:(NSPoint)screenPoint;
- (void)componentFitButtonDidEndDragging:(ZMToolBarComponent *)component screenPoint:(NSPoint)screenPoint;
- (BOOL)componentShouldTriggerFitButtonClick:(ZMToolBarComponent *)component;
@end

@interface ZMToolBarComponent : NSObject
@property (nonatomic, assign, readonly) BOOL isDecorationComponent;
@property (nonatomic, readonly, nullable) __kindof NSView *view;//override it
/// Please use this property to control whether the view should showing in toolbar.
/// And don't set view's hidden property directly
@property (nonatomic, assign) BOOL viewVisibility;
@property (nonatomic, assign, readonly) NSRect viewFrameInScreen;
@property (nonatomic, assign, readonly) BOOL shouldShowButton;
@property (nonatomic, assign, readonly) CGFloat effectiveAlpha;

@property (nonatomic, weak) id<ZMToolBarComponentDelegate> delegate;

@property (nonatomic, strong) ZMMTDelayCall *updateCall;
@property (nonatomic, strong) ZMMTDelayCall *updateAndRelayoutCall;

- (void)updateUI;

- (void)updateBadge;
- (int)badgeNumber;
- (NSInteger)badgeOffsetX;
- (void)showBadgeNumber:(int)badgeNumber;

- (BOOL)isOptionMenuShowing;
- (BOOL)closeOptionMenu;

- (BOOL)isTipShowing;//override it

@property (nonatomic, copy, nullable) NSString *identifier;
- (void)prepareForDragInto;
- (void)dragIntoCancelled;
- (void)dragIntoEnded;

#pragma mark - Telemetry
#ifdef __cplusplus
@property (nonatomic, assign) UuiEventLocation eventLocation;
@property (nonatomic, assign) UuiEventTrackType eventTrackType;
@property (nonatomic, assign) UuiEventLocation menuButtonLocation;
@property (nonatomic, assign) UuiEventTrackType menuButtonTrackType;
#endif

- (BOOL)shouldSkipEventTrackingAssert;
- (BOOL)shouldSkipButtonClickEventTracking;
@end

typedef NS_ENUM(NSInteger, ZMToolBarComponentShowMenuResult) {
    ZMToolBarComponentShowMenuResultCreationFailed,
    ZMToolBarComponentShowMenuResultBlocked,
    ZMToolBarComponentShowMenuResultClosed,
    ZMToolBarComponentShowMenuResultOK,
};

@interface ZMToolBarComponent ()
@property (nonatomic, strong, nullable) ZMToolbarButton *button;
@property (nonatomic, strong, readonly) ZMMTToolbarItemPigments *itemPigments;
- (void)onButtonClicked:(id)sender NS_REQUIRES_SUPER;
- (void)onButtonRightClicked:(id)sender;
- (void)onMenuButtonClicked:(id)sender;
/// Called after the toolbar More button is clicked. Subclasses may override.
- (void)onMoreButtonClick:(id)sender;

- (void)trackButtonEvent:(id)sender;
- (void)trackMenuButtonEvent:(id)sender;
- (void)trackMenuItemEvent:(ZMMenuItem *)sender;

- (BOOL)shouldGenerateMenuItems;
- (nullable NSMutableArray<id<ZMMenuItemProtocol>> *)generateMenuItems;
/// Defaults to generateMenuItems; subclasses may adapt the menu structure to its presentation context.
- (nullable NSMutableArray<id<ZMMenuItemProtocol>> *)generateMenuItemsWithContext:(nullable id)context;
- (void)onMenuItemClicked:(ZMMenuItem *)sender;
- (nullable ZMToolbarMoreMenuItemData *)getAndUpdateMoreMenuItemData;
- (ZMToolbarMoreMenuItemData *)forceGetAndUpdateMoreMenuItemData;

+ (Class)optionMenuClass; // Must be ZMMenu or subclass of ZMMenu
@property (nonatomic, strong, nullable) ZMMenu *optionMenu;
@property (nonatomic, strong, nullable) id optionMenuContext;
- (ZMToolBarComponentShowMenuResult)showOptionMenuIfNeeded;
- (ZMToolBarComponentShowMenuResult)showOptionMenuIfNeededWithContext:(nullable id)context;
- (ZMMenu *)createOptionMenuWithContext:(nullable id)context;
- (nullable ZMMenu *)configOptionMenu:(ZMMenu *)optionMenu context:(nullable id)context;
- (void)popUpOptionMenu:(ZMMenu *)optionMenu context:(nullable id)context;
- (void)relayoutOptionMenu;

- (BOOL)usePMenu;
@property (nonatomic, strong, nullable) PZMMenu *optionPMenu;
- (PZMMenu *)createOptionPMenuWithContext:(nullable id)context;
- (nullable PZMMenu *)configOptionPMenu:(PZMMenu *)optionMenu context:(nullable id)context;
- (void)popUpOptionPMenu:(nullable PZMMenu *)optionMenu context:(nullable id)context;
- (void)relayoutOptionPMenu;

- (void)requestCloseMenu:(id)inMenu;
- (NSRect)optionMenuTargetRectWithContext:(nullable id)context;
- (NSView *)menuTargetView;
- (nullable NSView *)menuTargetViewWithPreferredView:(nullable NSView *)preferredView;

@property (nonatomic, strong) ZMMenu *pinMenu;
- (void)closePinMenu;
- (nullable ZMMenu *)configPinMenu:(ZMMenu *)pinMenu;
- (void)onMoreMenuCellRightMouseDown:(NSEvent *)event cellView:(NSView *)cellView hostMenu:(ZMMenu *)hostMenu;

- (BOOL)isInFitBar;

- (BOOL)shouldObserveHotKeyValueChangedNotification;
- (void)onHotkeyValueDidChangeNotification:(NSNotification*)noti;

- (void)closeTips;

#ifdef __cplusplus
- (void)trackToolbarInteractionWithFeatureName:(e_meetings_MeetingInteractV2_feature_name)featureName
                                     eventName:(e_meetings_MeetingInteractV2_event_name)eventName
                                  isMenuAction:(BOOL)isMenuAction;
- (void)trackToolbarInteractionWithFeatureName:(e_meetings_MeetingInteractV2_feature_name)featureName
                                     eventName:(e_meetings_MeetingInteractV2_event_name)eventName
                                       context:(nullable NSString *)context
                                  isMenuAction:(BOOL)isMenuAction;
#endif

@end

@interface ZMToolBarComponent (ZMMTToolbarDraggableButtonDelegate) <ZMMTToolbarDraggableButtonDelegate>
@end

@interface ZMToolBarComponent (ZMFitToolbarButtonDelegate) <ZMFitToolbarButtonDelegate>
@end

@interface ZMToolBarSeparatorComponent : ZMToolBarComponent
@end

NS_ASSUME_NONNULL_END

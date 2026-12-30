//
//  ZMTopbarBaseItem.h
//  VideoUI
//
//  Created by Michael Lin on 2021/11/22.
//  Copyright © 2021 zoom.us. All rights reserved.
//

#import <Cocoa/Cocoa.h>
#import <zVideoUIBridge/ZMMTFlowViewItem.h>
#import <zVideoUIBridge/ZMTopbarStatusPortocol.h>
#import <zVideoUIBridge/IZMMTTopBarMgr.h>

/// Drawn size for indicator glyphs on the meeting **info** topbar (right side of titlebar: recording, meeting info, dogfood, etc.).
FOUNDATION_EXPORT const CGFloat kZMMeetingInfoTopbarIconSize;

/// Canonical vertical gap (in pt) between a topbar button's bottom edge and any hover/click panel,
/// popup, or bubble that anchors directly below it. The source of truth is the `...` More menu's
/// `bubbleGap` — every other native-window or bubble popup under a topbar button must match this so
/// the visual rhythm is consistent across Meeting Info, AI Companion, My Notes, Voice Translation, etc.
FOUNDATION_EXPORT const CGFloat kZMTopbarPopupOffsetY;

NS_ASSUME_NONNULL_BEGIN

@class ZMTopbarBaseItem, ZMInfoHelpButton;

@protocol ZMTopbarBaseItemDelegate <NSObject>
@optional
- (void)topbarItemRelayoutSuperUI;

- (ZMMTType)topbarViewControllerType;
- (ZMTopbarStyle)topbarUsingStyle;

- (BOOL)topbarItemShouldShowForType:(ZMTopbarItemType)type;

- (void)topbarItemShouldShowChangedForType:(ZMTopbarItemType)type;

- (void)topbarItemIsShowingChangedForItem:(ZMTopbarBaseItem *)item;

// Called synchronously right before an item that currently owns first responder
// transitions to hidden. Delegate should move first responder to a sibling item
// so that the subsequent removeFromSuperview (triggered by the flow view's relayout)
// does not bounce focus back to the window itself.
- (void)topbarItemWillHideWithFocus:(ZMTopbarBaseItem *)item;

@end

@interface ZMTopbarBaseItem : ZMMTFlowViewItem

- (void)closePopupForOutsideTouch;

- (void)update;

- (BOOL)isTipShowing;
- (void)prepareToShowTip;

- (BOOL)shouldShowButton;
- (BOOL)topbarItemShouldShow;

- (nullable NSView *)generateContentView;

- (BOOL)isToolbarHidden;
- (BOOL)shouldHideByFollowToolbar;

- (void)relayoutSuperUI;

- (ZMTopbarStyle)topbarStyle;
- (ZMMTType)topbarVCType;
+ (NSColor *)defaultBackgroundColor;
+ (NSColor *)defaultHoverBackgroundColor;
+ (NSColor *)defaultPressBackgroundColor;
+ (BOOL)isLightModeTopbarPanelAppearance;

/// Called when the effective meeting appearance changes. Subclasses that own
/// appearance-dependent artwork should refresh it here.
- (void)meetingAppearanceDidChange;

- (NSColor *)targetBackgroundColor;
- (NSColor *)targetTitleNormalColor;
- (NSColor *)contentColor;
- (NSColor *)borderColor;
- (NSColor *)hoverBackgroundColor;
- (NSColor *)pressBackgroundColor;
- (NSArray<NSColor *> *)aiActiveGradientColors;

- (int)targetButtonHeight;
- (int)targetButtonWidth;
- (int)targetRadius;
@property (nonatomic, assign, readonly) int targetFontSize;
- (BOOL)allowCollapsed;

@property (nonatomic, assign, readonly) BOOL isPrimaryItem;

- (ZMTopbarItemType)itemType;

- (void)contentViewWillAppear;
- (void)contentViewDidAppear;
- (void)contentViewWillDisappear;
- (void)contentViewDidDisappear;

/// Called before an item is removed by the topbar manager, including when no view is loaded.
- (void)prepareForRemoval;

- (NSRect)contentViewFrame;
- (nullable NSScreen *)contentViewScreen;

@property (nonatomic, weak) id<ZMTopbarBaseItemDelegate> delegate;
@property (nonatomic, assign) BOOL shouldShow;
@property (nonatomic, assign) BOOL isShowing;

@property (nonatomic, assign, readonly) CGFloat horizontalMargin;
@property (nonatomic, assign, readonly) CGFloat verticalMargin;
@property (nonatomic, assign, readonly) CGFloat centerMargin;

#pragma mark - create default button
- (ZMButton *)generateDefaultTextButton;
- (void)layoutTextButton:(ZMButton *)button;
- (void)setDefaultStyleForFloatingButton:(ZMButton *)button;
- (ZMInfoHelpButton *)generateDefaultInfoHelpButton;
- (ZMButton *)generateDefaultIconButton;

@end

NS_ASSUME_NONNULL_END

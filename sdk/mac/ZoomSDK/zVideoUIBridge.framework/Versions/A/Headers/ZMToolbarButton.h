//
//  ZMToolbarButton.h
//  ZMMTNewUIDemo
//
//  Created by francis zhuo on 19/02/2020.
//  Copyright © 2020 zoom. All rights reserved.
//

#import <zVideoUIBridge/ZMMTTheme.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMToolbarThemeButton : ZMButton
@property(nonatomic, strong, null_resettable) NSString *currentIconId;
@property(nonatomic, strong, nullable) ZMMTButtonPigment* pigment;
@end

@class ZMMTToolbarDraggableButton;
@protocol ZMMTToolbarDraggableButtonDelegate <NSObject>
- (BOOL)toolbarButtonCanBeDragged:(ZMMTToolbarDraggableButton *)toolbarButton;
- (BOOL)toolbarButton:(ZMMTToolbarDraggableButton *)toolbarButton mouseDragged:(NSEvent *)event;
- (BOOL)toolbarButton:(ZMMTToolbarDraggableButton *)toolbarButton moveLeft:(NSEvent *)event;
- (BOOL)toolbarButton:(ZMMTToolbarDraggableButton *)toolbarButton moveUp:(NSEvent *)event;
- (BOOL)toolbarButton:(ZMMTToolbarDraggableButton *)toolbarButton moveDown:(NSEvent *)event;
- (BOOL)toolbarButton:(ZMMTToolbarDraggableButton *)toolbarButton moveRight:(NSEvent *)event;
@optional
- (BOOL)toolbarButton:(ZMMTToolbarDraggableButton *)toolbarButton touchDraggedWithGesture:(NSPanGestureRecognizer *)gesture;
@end

typedef NS_OPTIONS(NSUInteger, ZMToolbarExcludeHoverAreaOptions) {
    ZMToolbarExcludeHoverAreaOptionsNone = 0,
    ZMToolbarExcludeHoverAreaOptionsLeft = 1 << 0,
    ZMToolbarExcludeHoverAreaOptionsBottom = 1 << 1,
    ZMToolbarExcludeHoverAreaOptionsRight = 1 << 2,
    ZMToolbarExcludeHoverAreaOptionsBottomLeftCorner = 1 << 3,
    ZMToolbarExcludeHoverAreaOptionsBottomRightCorner = 1 << 4,
};

@interface ZMMTToolbarDraggableButton : ZMToolbarThemeButton
@property(nullable, assign) SEL rightClickAction;
@property(nonatomic, weak) id<ZMMTToolbarDraggableButtonDelegate> dragDelegate;

@property (nonatomic, assign) ZMToolbarExcludeHoverAreaOptions excludeHoverAreaOptions;
- (BOOL)canBeginTouchDrag;
- (void)handleTouchDragGesture:(NSPanGestureRecognizer *)gesture;
@end

typedef NS_ENUM(NSInteger, ZMToolbarMenuButtonPosition) {
    ZMToolbarMenuButtonPositionTop,
    ZMToolbarMenuButtonPositionCenter,
};

@interface ZMToolbarButton : ZMMTToolbarDraggableButton
@property(nonatomic, assign) BOOL showMenuButton;
@property(nonatomic, assign) BOOL isMenuShowingOnMenuButton;
@property(nonatomic, null_resettable, strong) ZMButton* menuButton;
- (nullable ZMButton *)existingMenuButton;
@property(nullable, assign) SEL menuButtonAction;
@property(nonatomic, assign) ZMToolbarMenuButtonPosition menuButtonPosition;
+ (ZMToolbarButton*)toolbarButton;
- (void)showRedBadgeWithNumber:(NSInteger)number offsetX:(NSInteger)offsetX;
- (void)hideRedBadge;
@property(nonatomic, assign, readonly) BOOL isShowingUnreadFlag;
- (void)showUnreadFlag;
- (void)hideUnredFlag;
- (void)showCountBadgeWithNumber:(NSInteger)number offsetX:(NSInteger)offsetX;
- (void)hideCountBadge;

- (CGFloat)widthToFitWithMinWidth:(float)minWidth badgeNumber:(NSInteger)number;//ZOOM-164278

@end
NS_ASSUME_NONNULL_END

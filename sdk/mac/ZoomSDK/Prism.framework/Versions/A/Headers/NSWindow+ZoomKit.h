//
//  NSWindow+ZoomKit.h
//  ZCommonUI
//
//  Created by Huxley on 2018/4/12.
//  Copyright © 2018 zoom. All rights reserved.
//

#import <Prism/ZMNSRectCorner.h>
#import <Prism/ZMDistance.h>

typedef NS_OPTIONS(NSUInteger, NSWindowShowAlertType) {
    NSWindowShowAlertNotSpecified = 0,
    NSWindowShowAlertPopup = 1 << 0,
    NSWindowShowAlertSheet = 1 << 1,
};

typedef NS_ENUM(NSUInteger, ZMWindowRadius) {
    ZMWindowRadiusBig = 32,    // corner radius for menu/list windows
    ZMWindowRadiusOverlay = 16, // corner radius for in-window alerts and toasts
    ZMWindowRadiusNormal = 12, // default corner radius for normal windows
    ZMWindowRadiusSmall = 8,    // corner radius for menu/list windows
};

NS_ASSUME_NONNULL_BEGIN

extern NSString *const KZMJoinMeetingFlowAnchor;

@interface NSWindow (Private)

- (BOOL)_shouldSnapSizeOnDoubleClick;
+ (BOOL)_shouldMiniaturizeOnDoubleClick;
+ (BOOL)_shouldZoomOnDoubleClick;
- (NSDictionary *)shadowParameters;
+ (BOOL)_shouldFillOnDoubleClick;
- (void)_zoomFill:(nullable id)sender;
+ (Class)frameViewClassForStyleMask:(NSUInteger)windowStyle;
@end

@interface NSWindow (ZoomKit)

/**
 discard origin touchbar, create a new one
 */
- (void)reloadTouchBar;
- (void)updateTouchBar;

@property NSPoint frameCenter;
@property (readonly) NSPoint boundsCenter;
@property (readonly, getter=isFullScreen) BOOL fullScreen;

@property (nonatomic, readonly, class) BOOL zmIgnoreFocusManage;
+ (void)zmBeginIgnoreFocusManage;
+ (void)zmEndIgnoreFocusManage;

@property (nonatomic, assign) BOOL zmFocusManaged; //!< default is NO

//MARK: typing
@property (nonatomic, readonly) BOOL inTyping;
@property (nonatomic, assign) BOOL protectsTypingFocus; //!< default is NO

//MARK: framw adjust
@property (readonly) NSRectCorner preferredAnchorConner;//default is NSRectCornerBottomLeft;
- (void)setFrameSize:(NSSize)size animate:(BOOL)animate;
- (void)setPosition:(NSPoint)position animate:(BOOL)animate;
- (void)adjustFrameInBoundary:(NSRect)boundary safeDistance:(ZMDistance)distance animate:(BOOL)animate;
- (void)adjustFrameInScreen;

- (void)setFrameSize:(NSSize)size anchorCorner:(NSRectCorner)corner animate:(BOOL)animate;
- (void)setPosition:(NSPoint)position forCorner:(NSRectCorner)corner animate:(BOOL)animate;
- (NSPoint)positionAtCorner:(NSRectCorner)corner;

+ (NSRect)adjustedFrame:(NSRect)frame inBoundary:(NSRect)boundary safeDistance:(ZMDistance)distance;

//MARK: anchor
- (void)anchor:(NSString *)anchorId;
- (NSPoint)anchorPoint:(NSString *)anchorId;
- (void)adjustFrameToAnchor:(NSString *)anchorId;
- (void)setFrame:(NSRect)frame atAnchor:(NSString *)anchorId;

//MARK: popup mask
APPKIT_EXTERN NSString * const kNSWindowAlertWindowWillBeReplace;
APPKIT_EXTERN NSString * const kNSWindowAlertViewWillBeReplace;

- (NSRect)startRectForSheet:(NSWindow *)sheet;//!< privite API to override
@property (readonly, nonatomic) NSWindowShowAlertType alertType;//!< default is NSWindowShowAlertPopup
@property (readonly, nonatomic) NSWindowShowAlertType advocateAlertTypeOnHostWindow;//!< priority: advocateAlertTypeOnHostWindow > alertType
@property (readonly, nullable, nonatomic) NSView *maskContentView;//!< default is contentView, subclass should override
@property (retain, nullable, nonatomic) __kindof NSView *alertView;//!< mask maskContentView, and popup this View(On a NSPureWindow), set nil will dismiss current alertWindow
@property (retain, nullable, nonatomic) __kindof NSViewController *alertViewController;
@property (retain, nullable, nonatomic) __kindof NSWindow *alertWindow;//!< mask maskContentView, and popup this Window
- (void)addAlertWindowToQueue:(NSWindow *)alertWindow priority:(NSInteger)priority;//!< show alertWindow sequentially
@property (readonly) NSRectCorner positingCornerInHostWindow;//!< NSRectCornerNotSpecified means center in hostWindow
@property (nonatomic, nullable) NSWindow *hostWindow;//!< do not set this property manually

@property (assign, readonly) NSUInteger masked;//!< Masked by NSVisualEffectView if available

@property(nullable, copy) NSColor* (^maskColorBlock)(void);

- (void)increaseMask;
- (void)decreaseMask;
- (void)increaseIgnoreClick;
- (void)decreaseIgnoreClick;

@property (readonly, retain, nullable) NSView *maskView;//!< do not maintain this View manually
@property (nonatomic, readonly) NSWindowShowAlertType effectiveAlertType;

#pragma mark - tab/shift+tab
- (BOOL)zmSelectNextKeyView;
- (BOOL)zmSelectPreviousKeyView;
@property(nonatomic, assign) BOOL supportTabGroup;
- (BOOL)zmSelectNextGroupView;
- (BOOL)zmSelectPreviousGroupView;

#pragma mark - resize
@property(assign) BOOL zm_inLiveResize;
- (void)zm_windowStartLiveResize;
- (void)zm_windowEndLiveResize;
- (void)zm_zoomFill:(nullable id)sender;
- (void)zm_onDoubleClickTitleBar;

#pragma mark - standard button
@property (readonly) NSButton *zmCloseButton;//_NSThemeWidget
@property (readonly) NSButton *zmMiniaturizeButton;//
@property (readonly) NSButton *zmZoomButton;//_NSThemeZoomWidget

/**
 Directly set the appearance of traffic lights (close, minimize, zoom buttons).
 Set nil to clear custom appearance (revert to window's default).
 Only effective on macOS 26+.
 */
@property (nonatomic, strong, nullable) NSAppearance *trafficLightsAppearance;

@end

@interface NSWindow (ZoomKit_RTL)
@property (nonatomic, readonly) BOOL isTitlebarRTL;

//auto means auto convert point to RTL Layout
- (NSPoint)autoPoint:(NSPoint)point;

- (void)setAutoFrameOrigin:(NSPoint)point;
- (void)setAutoFrameSize:(NSSize)size anchorCorner:(NSRectCorner)corner animate:(BOOL)animate;

@end

@interface NSWindow (ZMBaseWindow)

@property (assign, nonatomic) CGFloat zmWidgetMinX; //default value 13
@property (assign, nonatomic) CGFloat zmTitleHeight; //default value 44

@end

NS_ASSUME_NONNULL_END

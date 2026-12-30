// Resize views shared by optional modules.

#import <Cocoa/Cocoa.h>
#import <Prism/ZMResizeView.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMResizeMaskView;

@protocol ZMResizeViewDelegate <ZMTrackingViewDelegate>
@optional
- (void)windowStartResize:(NSWindow *)sender;
- (NSSize)windowWillResize:(NSWindow *)sender toSize:(NSSize)frameSize resizedFromEdge:(ZMResizeEdge)edge;
- (void)windowDidResize:(NSWindow *)sender toFrame:(NSRect)frame;
- (void)windowEndResize:(NSWindow *)sender;

- (void)mouseEnteredView:(NSView*)sender;
- (void)mouseExitedView:(NSView*)sender;

- (BOOL)windowDidResizeUsingKeyboardWithDirectionEdge:(ZMResizeEdge)edge;
@end

@protocol ZMResizeMaskViewDelegate <NSObject>
@optional
- (void)maskView:(ZMResizeMaskView *)maskView directionEdge:(ZMResizeEdge)edge;
- (BOOL)maskView:(ZMResizeMaskView *)maskView didResizeUsingKeyboardWithDirectionEdge:(ZMResizeEdge)edge;
@end

@interface ZMResizeView : ZMTrackingView <ZMResizeMaskViewDelegate>
@property(nonatomic, assign) ZMResizeEdge allowResizeEdge;
@property(nonatomic, assign) ZMResizeEdge resizingEdge;
@property(nonatomic, weak) id<ZMResizeViewDelegate> delegate;
@property(nonatomic, assign) int cornerWidth;
@property(nonatomic, assign) int edgeWidth;

- (void)updateCursorRects;

- (ZMResizeMaskView *)generateMaskViewWithEdge:(ZMResizeEdge)edge;

@end

@interface ZMResizeMaskView : NSView
@property(nonatomic, assign) ZMResizeEdge maskEdge;
@property (nonatomic, weak) id<ZMResizeMaskViewDelegate> delegate;

@property (nonatomic, strong, null_resettable) NSColor *strokeColor;
@property (nonatomic, copy, nullable) NSBezierPath *(^pathForEdgeBlock)(ZMResizeMaskView *aMaskView, ZMResizeEdge edge);
@end

@interface ZMResizeEdgeView : NSView
@property(nonatomic,retain) NSCursor* cursor;

+ (void)recyclingVideoView:(ZMResizeEdgeView*)view;
+ (ZMResizeEdgeView*)getNewVideoView;
@end

NS_ASSUME_NONNULL_END

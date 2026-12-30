//
//  ZMMTSidePanel.h
//  VideoUIBridge
//
//  Created by Devl on 7/16/25.
//

#import <zVideoUIBridge/ZMInvisibleWindow.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTSidePanelItem;

@protocol ZMMTSidePanelDelegate <NSWindowDelegate>
@optional
- (void)windowClickClose:(NSButton *)sender;

@end

@interface ZMMTSidePanel : ZMPanel
@property (weak) id<ZMMTSidePanelDelegate> delegate;
@property (nonatomic, assign) BOOL useZMKeyboardNavigationOrder;
@property (nonatomic, strong, nullable) ZMMTSidePanelItem *item;
/// Overrides the visible header title. A nil value uses the window title.
@property (nonatomic, copy, nullable) NSString *panelDisplayTitle;
/// Defaults to YES. Set to NO before showing a panel with a preset frame.
@property (nonatomic, assign) BOOL centersOnFirstShow;

- (instancetype)init;
- (instancetype)initWithContentRect:(NSRect)contentRect;
- (void)showWithContentView:(NSView*)view;
- (void)showPanel;
- (void)addTopRightView:(NSView*)view;

@end

NS_ASSUME_NONNULL_END

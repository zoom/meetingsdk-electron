//
//  ZMMTSidePanelItem.h
//  VideoUI
//
//  Created by Francis Zhuo on 4/24/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <ZoomUnit/ZoomUnit.h>
#import <zVideoUIBridge/IZMSidePanelWebBridge.h>

@class ZKButton;

NS_ASSUME_NONNULL_BEGIN

@interface ZMMTSidePanelHeadView : ZMSidePanelBaseHeadView
@property (nonatomic, retain) NSStackView* btnStackView;
- (void)initSubviews;
- (void)initTitle;
- (void)updateTitle:(NSString*)title;
- (void)updateTitle:(NSString*)title toolTip:(nullable NSString*)toolTip;
- (void)updateTitleLineBreakMode:(NSLineBreakMode)mode;
- (void)onActionButtonClicked:(id)sender;
- (void)reloadViewContent;
- (void)addActionButton:(ZMButton*)button;
- (void)removeActionButton:(ZMButton*)button;
@end

@protocol IZMMTSidePanelMgr;
@protocol IZMSidePanelWebTarget;
@interface ZMMTSidePanelItem : ZMSidePanelItem <IZMSidePanelWebTarget>
@property(copy) void (^onCloseAction)(void);
@property(copy) void (^onMiniaturizedAction)(void);
@property(copy) void (^onDeminiaturizedAction)(void);
@property(copy) void (^onPopupAction)(void);
@property(copy) void (^onPopinAction)(void);
@property(copy) void (^onExpandAction)(void);
@property(copy) void (^onCollapseAction)(void);
@property(copy) void (^onBackupAction)(ZMSidePanelWindowAction action);
@property(copy) void (^onRestoreAction)(ZMSidePanelWindowAction action);

@property(weak) id<IZMMTSidePanelMgr> sidePanel;
@property(nonatomic, strong, readonly) ZKButton *popinButton;
@property(nonatomic, assign) BOOL forceHidePopinButton;
@property(nonatomic, assign) ZMSidePanelKind sidePanelKind;

- (NSView*)generateHeadView;//for override

- (void)updateTitle:(NSString*)title;

- (void)updateTitle:(NSString*)title toolTip:(nullable NSString*)toolTip;

- (void)updateBoldTitle:(NSString*)title;

- (void)setNeedsRestore:(BOOL)needed;

- (void)updateActionButtons;

- (BOOL)isItemShowing;
@end


NS_ASSUME_NONNULL_END

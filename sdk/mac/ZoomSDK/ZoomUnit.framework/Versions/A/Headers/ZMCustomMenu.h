//
//  ZMCustomMenu.h
//  ZCommonUI
//
//  Created by John on 11/25/14.
//  Copyright (c) 2014 zoom. All rights reserved.
//

#import <Cocoa/Cocoa.h>
@class ZMUILibPopupDlg;

@protocol ZMCustomMenuItem
- (void)setItemState:(int)state;
- (void)setItemSelect:(BOOL)flag;
- (BOOL)isItemSelected;
- (BOOL)isItemSelectable;
- (void)sendItemAction;
- (NSView*)getItemView;
- (float)preferedWidth;
@end

@interface ZMMenuControlView : NSView
{
    BOOL                _isHover;
    NSTrackingArea*     _trackingArea;
}
@property(nonatomic, strong) NSTrackingArea* trackingArea;
@end

@interface ZMCustomMenu : NSObject
{
    float               _width;
    NSMutableArray*     _itemArray;
    ZMMenuControlView*  _controlView;
    ZMUILibPopupDlg*    _popupWindow;
}
@property(nonatomic, assign) float                  width;
@property(nonatomic, strong) ZMMenuControlView*     controlView;
@property(nonatomic, strong) ZMUILibPopupDlg*       popupWindow;

- (void)popupMenuForView:(NSView*)view;
- (void)addItem:(id<ZMCustomMenuItem>)item;
- (void)removeItem:(id<ZMCustomMenuItem>)item;
- (float)preferedWidth;
- (float)relayOut;
- (NSInteger)numberOfItems;
- (void)removeAllItems;
@end

//
//  ZMFloatOutlineView.h
//  zVideoUI
//
//  Created by Francis Zhuo on 2020/7/1.
//  Copyright © 2020 zoom.us. All rights reserved.
//

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN
@interface NSTreeNode(zoomKit)
@property(copy) NSString* identifier;
- (void)makeAutoIdentifier;
@end

@class ZMFloatOutlineView;
@protocol ZMOutlineViewDelegate <NSOutlineViewDelegate>
- (nullable NSView *)outlineView:(ZMFloatOutlineView *)outlineView floatViewForItem:(id)item;
- (NSString*)outlineView:(ZMFloatOutlineView *)outlineView identifierForItem:(id)item;
- (void)outlineView:(ZMFloatOutlineView *)outlineView boundsDidChanged:(id)sender;
@optional
- (void)outlineView:(ZMFloatOutlineView *)outlineView userLiveScroll:(id)sender;
@end

@interface ZMFloatOutlineView : NSOutlineView
@property (nullable, weak) id <ZMOutlineViewDelegate> delegate;
- (void)selectAndVisibleRowWithItem:(id)item;
- (__kindof NSView*)displayingFloatViewWithItem:(id)item;
- (NSArray<__kindof NSView*>*)displayingFloatViews;
@end

NS_ASSUME_NONNULL_END

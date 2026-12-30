//
//  ZMMTFlowItem.h
//  CommonUIDemo
//
//  Created by Michael Lin on 2021/11/15.
//

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTFlowViewItem;
@protocol ZMMTFlowViewItemDelegate <NSObject>

@optional
- (void)flowViewItemSizeChanged:(ZMMTFlowViewItem *)item;

@end

typedef NS_ENUM(NSUInteger, ZMMTFlowItemAlignment) {
    ZMMTFlowItemAlignmentNotSet = 0,
    ZMMTFlowItemAlignmentLeft,
    ZMMTFlowItemAlignmentRight,
};

typedef NS_ENUM(NSUInteger, ZMMTFlowItemSizeLayout) {
    ZMMTFlowItemSizeLayoutStatic = 0,//default
    ZMMTFlowItemSizeLayoutDynamic,
};

@interface ZMMTFlowViewItem : NSViewController

- (instancetype)initWithContentView:(NSView *)contentView;
- (instancetype)initWithContentView:(NSView *)contentView alignment:(ZMMTFlowItemAlignment)alignment;

@property (nonatomic, weak) id<ZMMTFlowViewItemDelegate> layoutDelegate;

- (void)contentViewRectInWindowDidChanged;
- (nullable NSView *)canBecomeKeySubview;

@property (nonatomic, retain) NSView *contentView;
@property (nonatomic, assign) ZMMTFlowItemAlignment alignment;
@property (nonatomic, assign) ZMMTFlowItemSizeLayout sizeLayout;

@end

NS_ASSUME_NONNULL_END

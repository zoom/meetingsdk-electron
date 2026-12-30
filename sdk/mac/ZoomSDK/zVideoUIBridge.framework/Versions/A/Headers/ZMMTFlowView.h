//
//  ZMMTFlowView.h
//  CommonUIDemo
//
//  Created by Michael Lin on 2021/11/15.
//

#import <Cocoa/Cocoa.h>
#import <zVideoUIBridge/ZMMTFlowViewItem.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMMTFlowView : NSView

@property NSEdgeInsets edgeInsets;
@property CGFloat horizontalMargin;
@property CGFloat verticalMargin;
@property (nonatomic, retain) NSArray<ZMMTFlowViewItem *> *viewItems;
@property (nonatomic, assign) CGFloat maxWidth;
@property (nonatomic, assign, readonly) CGFloat suitableWidth;
@property (nonatomic, assign) ZMMTFlowItemAlignment forceAlignment;

- (void)addSubview:(NSView *)view alignment:(ZMMTFlowItemAlignment)alignment;

- (void)removeSubview:(NSView *)view;

- (void)addItem:(ZMMTFlowViewItem *)item;

- (void)removeItem:(ZMMTFlowViewItem *)item;

@end

NS_ASSUME_NONNULL_END

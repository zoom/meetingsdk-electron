//
//  ZMConfSharingDecorativeView.h
//  VideoUI
//
//  Created by walt.li on 8/8/23.
//  Copyright © 2023 zoom.us. All rights reserved.
//

#import <Cocoa/Cocoa.h>
#import "ZPConfSharingRender.h"

NS_ASSUME_NONNULL_BEGIN

@class ZMUser;
@class ZMShareSource;
@class ZMConfSharingDecorativeView;

@protocol ZMConfSharingDecorativeViewDelegate <NSObject>

- (NSEdgeInsets)contentInsetsForWaterMarkInDecorativeView:(ZMConfSharingDecorativeView *)view;

- (BOOL)isInMinBox;

@optional
// Sub-rect for the share watermark; return NSZeroRect to use whole bounds. Used to scope to the share content region in single-instance presenter layouts.
- (NSRect)waterMarkRectInDecorativeView:(ZMConfSharingDecorativeView *)view;
@end

@interface ZMConfSharingDecorativeView : NSView

@property (weak) id<ZMConfSharingDecorativeViewDelegate> viewDelegate;
@property (class, readonly) Class                   waitingViewClass;
@property (weak) ZPConfSharingRender *sharingRender;

- (void)onStartSubscribe:(ZMShareSource *)shareSource;
- (void)onStopSubscribe;
- (void)onUserReceivingStatusChanged;
- (BOOL)shouldShowWaitingView;

- (BOOL)shouldShowWaterMark;
- (void)updateWaterMarkView;
- (void)showWaterMarkView;
- (void)hideWaterMarkView;
- (void)updateWaterMarkFrame;
@end

NS_ASSUME_NONNULL_END

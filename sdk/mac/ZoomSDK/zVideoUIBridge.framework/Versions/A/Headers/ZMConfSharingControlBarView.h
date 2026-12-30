//
//  ZMConfSharingControlBarView.h
//  VideoUI
//
//  Created by walt.li on 4/25/23.
//  Copyright © 2023 zoom.us. All rights reserved.
//


NS_ASSUME_NONNULL_BEGIN

@protocol ZMConfSharingControlBarViewDelegate <NSObject>
@optional
//action
- (void)barViewOnNextSlide;
- (void)barViewOnPrevSlide;
- (void)barViewOnAnnobuttonClicked;
- (void)barViewScale:(CGFloat)scale;
- (void)barViewFitWindow;
//parameter
- (CGFloat)barViewCurrentScale;
- (CGFloat)barViewFitWindowScale;
- (BOOL)barViewCoveredByToolBar;
- (BOOL)barViewIsMouseOnAnno;
- (CGFloat)bottomMargin;
- (NSPoint)barViewAnnoCenterPoint;
- (NSRect)barViewAnnoFrame;
- (BOOL)barViewAnnoVisible;
//state
- (void)barViewMouseMoved;
- (void)barViewMouseExited;
//ability
- (BOOL)barViewSupportZoomInOut;
- (BOOL)barViewSupportSlideControl;
@end

@interface ZMConfSharingControlBarView : NSView
@property (nullable, nonatomic, weak) id<ZMConfSharingControlBarViewDelegate> barDelegate;
@property (nonatomic, assign) ZMMTType viewType;

//slide control
- (void)showSlideControl:(NSString *)userName;
- (void)updateSlidePageInfoWithCurrentPage:(NSUInteger)currentPage
                                 totalPage:(NSUInteger)totalPage;
- (void)hideSlideControl;
- (void)resetSlideControlPosition;
- (BOOL)isSlideControlVisible;

//annotation button
- (void)onAnnoButtonPositionChanged;
//zoom in/out
- (void)showZoomView;
- (void)hideZoomView;
- (void)updateCurrentScale:(CGFloat)scale;
- (void)updateZoomViewPosition;

- (void)hide;
- (BOOL)isAbleToHideSelf;
- (void)onUserNameChanged:(NSString *)userName;
- (CGFloat)bottomMargin;
@end

NS_ASSUME_NONNULL_END

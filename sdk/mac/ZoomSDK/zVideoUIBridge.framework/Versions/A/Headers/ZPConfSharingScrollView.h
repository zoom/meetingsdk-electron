//
//  ZPConfSharingScrollView.h
//  SaasBeeConfUIModule
//
//  Created by Justin on 4/17/12.
//  Copyright (c) 2012 Zipow. All rights reserved.
//

#import <Cocoa/Cocoa.h>

@protocol ZMConfSharingScrollViewDelegate <NSObject>
- (BOOL)isScrollViewInFitWinAspectMode;
- (void)scrollViewShowAutoScrollingTip;
- (BOOL)shouldScrollViewAutoScrollByMouseOnEdge;
- (BOOL)scrollViewSupportZoomInOut;
- (BOOL)isScrollViewInRemoteControl;
- (void)scrollViewMouseMoved;
- (void)scrollViewMouseExited;
- (void)scrollViewZoomInOut:(CGFloat)delta pt:(NSPoint)pt;//pt in the scollview's coordinate
- (void)scrollViewSetFitToWinAspectMode;
- (void)scrollViewScrolledPoint;
- (void)scrollViewKeyDown:(NSEvent *)event;
@end

@interface ZPConfSharingScrollView : NSScrollView

@property (nonatomic, readwrite, weak)id<ZMConfSharingScrollViewDelegate>   viewDelegate;
@property (nonatomic, assign) CGPoint currentScrollPoint;

- (void)cleanUp;
- (void)zmScrollByOffset:(NSSize)offset;//ZOOM-21100
- (void)scrollDocViewPointByExternal:(NSPoint)point;
@end

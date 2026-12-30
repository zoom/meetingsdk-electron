//
//  ZMConfSharingViewControllerBase.h
//  SaasBeeConfUIModule
//
//  Created by walt.li on 10/21/21.
//  Copyright © 2021 zoom.us. All rights reserved.
//

#import "ZMConfSharingViewControllerDef.h"
#import <zVideoUIBridge/ZMMTShareStatusProtocol.h>
#import <zVideoUIBridge/ZMMTConstants.h>
#import <zVideoUIBridge/ZMMTBaseViewController.h>
#import <zVideoUIBridge/IZPConfLayoutMgr.h>

NS_ASSUME_NONNULL_BEGIN
@class ZMConfSession;
@class ZMShareSource;
@class ZPConfSharingView;
@class ZPConfSharingContent;
@class ZPConfSharingScrollView;
@class ZMConfSharingControlBarView;
@class ZMConfSharingDecorativeView;
@class ZMMTSharingVideoCellView;
@class ZMConfSharingRecordingInfo;

@interface ZMConfSharingViewZoomInfo : NSObject

@property (nonatomic, assign) CGFloat zoomScale;
@property (nonatomic, assign) ZMConfSharingAspectMode aspectMode;
@property (nonatomic, assign) CGPoint ptBase;
@property (nonatomic, assign) CGPoint currentScrollPoint;
@property (nonatomic, assign) CGRect referenceFrame;

@end

@class ZMConfSharingViewControllerBase;
@protocol ZMMTShareViewControllerDelegate <NSObject>
@optional
- (void)onShareViewWillStartSharing:(ZMConfSharingViewControllerBase*)viewController;
- (void)onShareViewDidStartSharing:(ZMConfSharingViewControllerBase*)viewController;
- (void)onShareViewWillStopSharing:(ZMConfSharingViewControllerBase*)viewController;
- (void)onShareViewDidStopSharing:(ZMConfSharingViewControllerBase*)viewController;
- (void)onShareViewFrameDidChanged:(ZMConfSharingViewControllerBase*)viewController;

- (void)onShareViewDidRender:(ZMConfSharingViewControllerBase*)viewController;
@end

@interface ZMConfSharingViewControllerBase : ZMMTBaseViewController<ZMMTForceUpdateProtocol,ZMMTShareStatusProtocol>
@property (nonatomic, weak) id<ZMMTShareViewControllerDelegate>   delegate;
@property (nonatomic, readonly, retain)NSImageView*               wallPaperView;
@property (nonatomic, readonly, retain)ZMMTSharingVideoCellView*  videoView;
@property (readonly, weak)NSView*                                 renderView;
@property (readonly, readonly, retain)ZPConfSharingView*          sharingVideo;
@property (readonly)ZPConfSharingContent*                         docView;
@property (readonly)ZPConfSharingScrollView*                      scrollView;
@property (readonly)ZMConfSharingControlBarView*                  controlBarView;
@property (readonly)ZMConfSharingDecorativeView*                  decorativeView;
@property (readonly) ZMConfSession*                               userConfSession;
@property (nonatomic, assign)float                                fZoomInZoomOutFactor;//ZOOM-17431 for zoom in and zoom out
@property (nonatomic, assign)BOOL                                 supportZoomInOut;
@property (nonatomic, assign)BOOL                                 supportLayouts;
@property (nonatomic, assign)ZMConfSharingAspectMode              aspectMode;
@property (nonatomic, readonly) ZMShareSource*                    zmShareSource;
@property (nullable, readonly) NSArray<ZMConfSharingRecordingInfo*>*        recordingInfos;

- (void)cleanUp;
- (void)destroyRender;
- (id<IZPConfLayoutMgr>)getLayoutMgr;
- (BOOL)isShareShowing;

- (void)windowDidEnterFullScreen;
- (void)windowWillExitFullScreen;
- (void)windowDidExitFullScreen;
- (void)lockVideo;
- (void)unlockVideo;


- (void)updateShareViewFrameRate;
- (void)setShareViewFrameRate:(int)nFrameRate;

- (NSScreen*)getSharedScreen;
- (BOOL)isFullscreen;
- (void)switchFullscreen;
- (void)relayoutUI;
- (void)relayoutSubview;
- (void)updateLayoutIfNeed;

- (void)getRecordingViewRect:(NSRect*)outViewRect destRect:(NSRect*)outDestRect;

- (BOOL)isNonFitWinAspectShareMode;
- (BOOL)isReceiveingVideoShare;//ZOOM-17431
- (BOOL)isReceivingDocShare;
- (BOOL)isFirstFrameRendered;
// resize
- (void) windowWillMove;
- (void) windowDidMove;
- (void) windowWillResize: (NSWindow*) sender toSize: (NSSize) frameSize;
- (void) windowDidResize;

- (void)refreshWatermark;

- (void)updateRetinaSupport;
- (void)startTrackingContentView;
- (void)stopTrackingContentView;
- (NSWindow*)getCurrentWindow;
- (BOOL)isReceivedDataLargerThanMyScreen;
- (void)updateSharingViewMode;
- (BOOL)amIReceiving;

//ZOOM-456386
- (CGFloat)bottomMargin;

// restore zoom info
- (ZMConfSharingViewZoomInfo *)getZoomScaleInfo;
- (void)syncWithZoomInfo:(ZMConfSharingViewZoomInfo *)zoomInfo;

- (BOOL)shouldShowBannerView;

@end

NS_ASSUME_NONNULL_END

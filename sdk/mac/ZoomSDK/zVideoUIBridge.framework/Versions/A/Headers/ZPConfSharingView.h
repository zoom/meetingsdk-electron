//
//  ZPConfSharingView.h
//  SaasBeeConfUIModule
//
//  Created by Justin on 3/1/12.
//  Copyright (c) 2012 Zipow. All rights reserved.
//

#import <AppKit/AppKit.h>
#import "ZMConfSharingAssistView.h"
#import "ZPConfSharingRender.h"

@class ZMUser;
@class ZMConfSession;
@class ZPConfSharingView;
@class ZMShareSource;

@protocol ZMConfSharingViewDelegate <NSObject>
- (void)onSharingViewReceiveCommand:(id)data;
@optional
- (void)onSharingViewRenderRegionChanged;
@end
@interface ZPConfSharingView : NSView <ZMConfSharingAssistViewDelegate, ZPConfSharingRenderDelegate> {
    ZPConfSharingRender*                    _sharingRender;
}

@property (nonatomic, retain)ZMShareSource           *zmShareSource;
@property (class, readonly)Class            sharingRenderClass;
@property (weak)id<ZMConfSharingViewDelegate>        viewDelegate;//ZOOM-21100
@property (nonatomic, readonly, weak)NSView          *renderView;
@property (nonatomic, readwrite, assign)BOOL         supportAnnotation;
@property (nonatomic, readwrite, assign)NSUInteger   nFrameRate;//fps
@property (nonatomic, readonly, retain)ZPConfSharingRender*      sharingRender;

+ (NSSize)getBaseViewSize;
//+ (NSSize)getViewSize;

- (void)cleanUp;
- (void)removeUser;
- (void)setShareViewMode1:(int)inMode1 mode2:(int)inMode2;
- (void)setShareViewFrameRate:(int)nFrameRate;
- (void)onSharingWindowZooming:(NSRect)newRect;
- (void)onViewSizeChanged:(NSRect)newRect;
- (void)updateOpenGLViewRect:(NSRect)rc;
- (void)lockVideo;
- (void)unlockVideo;
- (void)clearRender;
- (void)destroyRender;
- (NSRect)getRenderRect;

//fly from nydus data then forward to ZPConfSharingMainViewController
- (void)receiveCommand:(id)data;//ZOOM-21100
@end

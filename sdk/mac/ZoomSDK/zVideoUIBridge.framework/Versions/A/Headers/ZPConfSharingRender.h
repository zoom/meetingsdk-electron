//
//  ZPConfSharingRender.h
//  SaasBeeConfUIModule
//
//  Created by Justin on 3/1/12.
//  Copyright (c) 2012 Zipow. All rights reserved.
//

#import <Foundation/Foundation.h>

@class ZPConfSharingView;
@class ZMUser;
@class ZMShareSource;

@protocol ZPConfSharingRenderDelegate <NSObject>
- (void)onSharingRenderRegionChanged;
@end

@interface ZPConfSharingRender : NSObject

@property (nonatomic, readwrite, retain)ZMShareSource*                  zmShareSource;
@property (nonatomic, readwrite, assign)BOOL                            everShownSharingContent;
@property (nonatomic, readonly, weak)ZPConfSharingView*                 sharingView;
@property (nonatomic, readwrite, retain)NSView*                         renderContainerView;
@property (nonatomic, readwrite, assign)BOOL                            supportAnnotation;

- (id)initWithView:(ZPConfSharingView*)sharingView;
- (void)onViewSizeChanged:(NSRect)newRect;
- (void)onSharingWindowZooming:(NSRect)newRect;
- (void)cleanUp;
- (void)subscribeVideo:(ZMShareSource *)shareSource;
- (void)subscribeVideo:(ZMShareSource *)zmShareSource frameRate:(NSUInteger)nFrameRate;
- (void)removeUser;
- (void)clearRender;
- (void)destroyRender;
- (void)setViewMode:(int)mode1 mode2:(int)mode2;
- (void)setShareViewFrameRate:(int)nFrameRate;
- (NSRect)getRenderRect;
- (BOOL)isFirstFrameRendered;
- (BOOL)isEqualWithRenderHandle:(void *)renderHandle;
@end

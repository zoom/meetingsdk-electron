//
//  ZMAnnoAttendeeMgr.h
//  VideoUI
//
//  Created by walt.li on 9/29/21.
//  Copyright © 2021 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/IZMMTAnnotationEventProtocol.h>
#import <zVideoUIBridge/ZMMTAnnotationHelper.h>

@class ZMShareSource;

@protocol ZMAnnoAttendeeMgrDelegate <NSObject>
- (void)onAnnotateUpdateFitbar;
- (void)onAnnotateEntryPointPositionChanged;
@end

NS_ASSUME_NONNULL_BEGIN

@interface ZMAnnoAttendeeMgr : NSObject <IZMMTAnnotationEventProtocol>

@property (weak, nullable) NSView *sharingVideo;
@property (weak, nullable) ZMShareSource *shareSource;
@property (weak) id<ZMAnnoAttendeeMgrDelegate> delegate;
@property (readonly, assign) NSPoint toolbarWindowCenterPoint;

- (void)cleanUp;

- (BOOL)isAnnotating;
- (BOOL)isSenderSupportAnnotation;

- (void)hideAnnoterToolbar;
- (void)showAnnoterToolbar;
- (BOOL)isAnnoterToolbarShown;

- (void)clearAllAnnotation;
- (void)clearMyAnnotation;
- (void)clearOthersAnnotation;

- (void)setEntryPointVisible:(BOOL)visible;
- (NSRect)getEntryPointFrame;
- (void)setEntryPointLocation:(NSPoint)topLeft
                     topRight:(NSPoint)topRight
                   bottomLeft:(NSPoint)bottomLeft
                  bottomRight:(NSPoint)bottomRight;
- (BOOL)isMoveOrHoverOnEntryPoint;

- (void)annotationSupportPropertyChanged;
- (void)userSendingShareStatusDidChanged;

@end

NS_ASSUME_NONNULL_END

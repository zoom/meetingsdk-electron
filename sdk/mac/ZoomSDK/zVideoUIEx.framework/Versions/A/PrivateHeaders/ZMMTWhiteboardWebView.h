//
//  ZMMTWhiteboardWebView.h
//  zVideoUIEx
//
//  Created by Devl on 2022/12/5.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMMTWhiteboardWebViewDelegate <NSObject>
- (void)webViewStatusChanged;
@end

@interface ZMMTWhiteboardWebView : NSView

@property (nonatomic, weak) id<ZMMTWhiteboardWebViewDelegate> delegate;
@property (nonatomic, readonly) BOOL isReady;

@end


@interface ZMMTWBDashBoardWebView : ZMMTWhiteboardWebView

- (void)loadDashboard;
- (void)unloadDashboard;

@end

@interface ZMMTWBCanvasWebView : ZMMTWhiteboardWebView

- (void)openCanvas:(NSString *)docId;
- (void)closeCanvas;

@property (nonatomic, copy, nullable) NSString* presentingDocID;//To avoid repeated loading

@end

NS_ASSUME_NONNULL_END

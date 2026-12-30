//
//  ZMWindowBorderView.h
//  ZMResizableWindowDemo
//
//  Created by francis zhuo on 2019/9/5.
//  Copyright © 2019 zoom. All rights reserved.
//

#import <Cocoa/Cocoa.h>
#import <Prism/ZMTrackingView.h>
@class ZMResizeMaskView;
typedef NS_OPTIONS(NSUInteger, ZMResizeEdge) {
    ZMResizeEdgeNone        = 0,
    ZMResizeEdgeWest        = 1<<0,
    ZMResizeEdgeNorthwest   = 1<<1,
    ZMResizeEdgeNorth       = 1<<2,
    ZMResizeEdgeNortheast   = 1<<3,
    ZMResizeEdgeEast        = 1<<4,
    ZMResizeEdgeSoutheast   = 1<<5,
    ZMResizeEdgeSouth       = 1<<6,
    ZMResizeEdgeSouthwest   = 1<<7,
    
    ZMResizeEdge4Side = ZMResizeEdgeWest|ZMResizeEdgeNorth|ZMResizeEdgeEast|ZMResizeEdgeSouth,
    ZMResizeEdgeCorner = ZMResizeEdgeNorthwest|ZMResizeEdgeNortheast|ZMResizeEdgeSoutheast|ZMResizeEdgeSouthwest,
    ZMResizeEdgeAll = ZMResizeEdge4Side|ZMResizeEdgeCorner,
};

NS_ASSUME_NONNULL_BEGIN

@interface NSCursor(ZMResize)
+ (NSCursor*)zmResizeEastWestCursor;
+ (NSCursor*)zmResizeNorthSouthCursor;
+ (NSCursor*)zmResizeNorthEastSouthWestCursor;
+ (NSCursor*)zmResizeNorthWestSouthEastCursor;
@end

NS_ASSUME_NONNULL_END

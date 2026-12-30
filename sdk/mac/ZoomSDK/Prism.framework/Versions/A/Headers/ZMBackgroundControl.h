//
//  ZMBackgroundControl.h
//  ZCommonUI
//
//  Created by John on 16/4/5.
//  Copyright (c) 2016 zoom. All rights reserved.
//

#import <Cocoa/Cocoa.h>
#import <Prism/NSView+ZoomKit.h>

//ZOOM-30336
typedef void(^ZMBlockViewDrawer)(NSRect bounds);
@interface ZMBlockView : ZMTagView{
    ZMBlockViewDrawer _blockViewDrawer;
}
@property(copy) ZMBlockViewDrawer blockViewDrawer;
- (void)cleanUp;
@end

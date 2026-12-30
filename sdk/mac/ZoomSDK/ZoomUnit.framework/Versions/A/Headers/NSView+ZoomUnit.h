//
//  NSView+ZoomUnit.h
//  ZoomUnit
//
//  Created by Huxley on 2018/4/11.
//  Copyright © 2018 zoom. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>

NS_ASSUME_NONNULL_BEGIN

///This file should always use MRC or will crach by hook_previousKeyView
@interface NSView (ZoomUnit)

@property (nonatomic) CGSize  size;
@property (nonatomic) CGFloat width;//by frame
@property (nonatomic) CGFloat height;//by frame

@end
NS_ASSUME_NONNULL_END


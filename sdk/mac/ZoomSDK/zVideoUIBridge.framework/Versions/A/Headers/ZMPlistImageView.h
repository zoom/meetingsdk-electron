//
//  ZMPlistImageView.h
//  zVideoUI
//
//  Created by Francis Zhuo on 2020/7/6.
//  Copyright © 2020 zoom.us. All rights reserved.
//


#import "ZMMTImageView.h"

NS_ASSUME_NONNULL_BEGIN

@class ZMPlistImageView;
@interface ZMPlistImageViewElement : NSAccessibilityElement
@property (nonatomic,weak) ZMPlistImageView *imageView;
@property (nonatomic,weak) NSView* positionView;
@property (nonatomic,assign) NSRect positionRect;
@end

@interface ZMPlistImageView : ZMMTImageView
@property(nullable, nonatomic, copy)NSString* description;
@property(nullable, nonatomic, copy)NSString* stateLable;

@property(nullable, nonatomic, strong)ZMPlistImageViewElement* accElement;
@end

NS_ASSUME_NONNULL_END

//
//  ZMWBErrorView.h
//  zPTUIEx
//
//  Created by Slevin Zhang on 2022/10/20.
//  Copyright © 2022 Zoom. All rights reserved.
//


NS_ASSUME_NONNULL_BEGIN

@interface ZMWBErrorView : ZMBaseView

@property (nonatomic, retain) ZMLabel *txtLabel;
@property (nonatomic, retain) ZMImageView *iconImage;
@property (nonatomic, retain) ZMButton *refreshButton;

- (instancetype)initWithTarget:(id)target andAction:(SEL)refreshAction;

@end

NS_ASSUME_NONNULL_END

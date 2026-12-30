//
//  ZMFitToolbarButton.h
//  VideoUI
//
//  Created by martin.yu on 1/24/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <Cocoa/Cocoa.h>
#import <zVideoUIBridge/ZMToolbarButton.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMFitToolbarButtonDelegate <NSObject>
- (void)onFitButtonWillStartDrag:(NSPoint)screenPoint;
- (void)onFitButtonIsDraging:(NSPoint)screenPoint;
- (void)onFitButtonDidEndDagged:(NSPoint)screenPoint;
- (BOOL)onFitButtonShouldTriggerClick;
@end

@interface ZMFitToolbarButton : ZMToolbarButton
@property (weak) id<ZMFitToolbarButtonDelegate> fitDelegate;

+ (instancetype)fitToolbarButton;
@end

NS_ASSUME_NONNULL_END

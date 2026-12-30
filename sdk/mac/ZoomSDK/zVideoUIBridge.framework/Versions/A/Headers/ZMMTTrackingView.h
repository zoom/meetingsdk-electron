//
//  ZMMTTrackingView.h
//  SaasBeeConfUIModule
//
//  Created by Francis Zhuo on 8/24/21.
//  Copyright © 2021 zoom.us. All rights reserved.
//

#import <zVideoUIBridge/ZMMTBaseView.h>
#import <zVideoUIBridge/ZMMTConstants.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMMTTrackingView : ZMMTBaseView
@property(assign) BOOL hovered;
/// Enables touch-click hover handling. Defaults to NO.
@property(nonatomic, assign) BOOL touchToHover;
/// Seconds before resetting hover after a touch click. Defaults to 3; <= 0 disables reset.
/// Changes apply to the next touch click.
@property(nonatomic, assign) NSTimeInterval touchHoverResetDelay;
@property(weak) id<ZMMTTrackingViewDelegate> delegate;
@end

NS_ASSUME_NONNULL_END

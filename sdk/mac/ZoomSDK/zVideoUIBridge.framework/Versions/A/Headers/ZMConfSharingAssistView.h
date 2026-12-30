//
//  ZMConfSharingContainerView.h
//  SaasBeeConfUIModule
//
//  Created by walt.li on 7/14/21.
//  Copyright © 2021 zoom.us. All rights reserved.
//

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMConfSharingAssistViewDelegate<NSObject>
- (void)receiveCommand:(id)data;
@end
@interface ZMConfSharingAssistView : NSView

@property (weak)id<ZMConfSharingAssistViewDelegate> delegate;
@end

NS_ASSUME_NONNULL_END

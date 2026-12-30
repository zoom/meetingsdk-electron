//
//  ZMMeetingWindowUtilProtocol.h
//  VideoUIBridge
//
//  Created by Justin on 3/8/13.
//  Copyright (c) 2013 Zipow. All rights reserved.
//

#import <Foundation/Foundation.h>

@protocol ZMMeetingWindowUtilProtocol <NSObject>
@required
- (void)toggleFullScreen;
- (BOOL)isFullScreen;
- (BOOL)isControlWindow;
@end

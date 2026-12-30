//
//  ZPStartViewSharingIndicator.h
//  SaasBeeConfUIModule
//
//  Created by Justin on 5/16/12.
//  Copyright (c) 2012 Zipow. All rights reserved.
//

#import <Foundation/Foundation.h>


@interface ZPStartViewSharingIndicator : NSView
@property (nonatomic, readwrite, weak) ZMShareSource* zmShareSource;
@property (nonatomic, readwrite, assign) BOOL       isInMinBox;

- (void)startIndicator;
- (void)stopIndicator;

@end

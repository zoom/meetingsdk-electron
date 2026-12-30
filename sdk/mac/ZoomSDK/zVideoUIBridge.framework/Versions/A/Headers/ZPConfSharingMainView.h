//
//  ZPConfSharingMainView.h
//  SaasBeeConfUIModule
//
//  Created by Justin Fang on 2/14/12.
//  Copyright (c) 2012 Zipow. All rights reserved.
//
#import <zVideoUIBridge/ZMMTBaseView.h>

@class ZPConfSharingMainView;
@protocol ZMConfSharingMainViewDelegate <NSObject>
@optional
- (BOOL)doubleClickedOnSharingMainView:(ZPConfSharingMainView*)mainView;
@end

@interface ZPConfSharingMainView : ZMMTBaseView
@property(nonatomic, weak) id<ZMConfSharingMainViewDelegate> viewDelegate;
@property(assign) BOOL isShareShowing;
- (void)startShare;
- (void)stopShare;

- (void)switchFullscreen;
@end

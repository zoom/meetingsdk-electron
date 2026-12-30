//
//  ZMMTShareViewStatusProtocol.h
//  VideoUIBridge
//
//  Copyright © 2021 zoom.us. All rights reserved.
//

#ifndef ZMMTShareViewStatusProtocol_h
#define ZMMTShareViewStatusProtocol_h

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMShareSource;
@class ZMConfSharingViewControllerBase;

@protocol ZMMTShareViewStatusProtocol <NSObject>

@optional
- (void)onShareViewWillStartSharing:(ZMConfSharingViewControllerBase *)viewController;
- (void)onShareViewDidStartSharing:(ZMConfSharingViewControllerBase *)viewController;
- (void)onShareViewWillStopSharing:(ZMConfSharingViewControllerBase *)viewController;
- (void)onShareViewDidStopSharing:(ZMConfSharingViewControllerBase *)viewController;

- (void)onShareViewGotRemoteControl:(ZMShareSource *)shareSource;
- (void)onShareViewLostRemoteControl:(ZMShareSource *)shareSource;
- (void)onShareViewStartedRemoteControl:(ZMShareSource *)shareSource;
- (void)onShareViewStoppedRemoteControl:(ZMShareSource *)shareSource;

- (void)onShareViewNeedUpdateTabUIForController:(ZMConfSharingViewControllerBase *)viewController;
@end

NS_ASSUME_NONNULL_END

#endif /* ZMMTShareViewStatusProtocol_h */

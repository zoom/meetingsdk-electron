//
//  IZPConfUIMgr.h
//  VideoUI
//
//  Created by martin.yu on 9/15/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#ifndef IZPConfUIMgr_h
#define IZPConfUIMgr_h

#import <zVideoUIBridge/IZMMTSharingViewController.h>

typedef NS_ENUM(NSUInteger, ZMMTLeaveMeetingAction) {
    ZMMTLeaveMeetingActionCancel,
    ZMMTLeaveMeetingActionLeave,
};

NS_ASSUME_NONNULL_BEGIN

typedef void (^ZMMTLeaveMeetingCompletion)(ZMMTLeaveMeetingAction action);

/**
 * @router ZMShared
 */
@protocol IZPConfUIMgr <ZMRoutableObject>
@property (nonatomic, readonly, assign) BOOL isConfReady;
@property (nonatomic, readonly, assign) BOOL isConfLeave;
@property (nonatomic, readonly, assign) BOOL isDualMode;
@property (nonatomic, readonly, assign) BOOL isMiniVideoMode;
@property (nonatomic, readonly, strong) NSString* thumbnailTitle;

- (void)shareClassicWhiteboard;

- (BOOL)respondsMeetingUIEvents;

- (void)startSendingShareForType:(NSInteger)type; //ZMSendingShareType

- (void)onStopSharing:(BOOL)isLeavingConf leaveSharingOnly:(BOOL)isLeavingSharingOnly;

- (void)askConfLeaveWithConfirm:(BOOL)confirm completion:(ZMMTLeaveMeetingCompletion)completion;

// Toast management (facade to IZMMTToastMgr)
- (void)addToast:(ZMToast *)toast;
- (void)removeToast:(ZMToast *)toast;
- (nullable ZMToast *)fetchToastWithIdentifier:(NSString *)identifier;

- (__kindof NSWindow *)confWindow;
- (void)minimizeConfWindow;
- (void)updateMeetingDisplayStyle;

- (BOOL)isDualMode;

- (BOOL)isInSilentMode;

@optional
- (BOOL)isJoiningFlow;

@optional //ZPConfUIMgr(Window)
// MinimalView support
- (void)enterMinimalViewMode;
- (void)exitMinimalViewMode;
- (NSRect)getMainViewRectInScreen;
- (void)updateWindowMode;

#ifdef BUILD_FOR_CLIENT_SDK
- (void)notifyConfUIEventToSDK:(int)type param1:(nullable void*)param1 param2:(nullable void*)param2;
- (BOOL)shouldRedirectCustomLiveStreamMenuForChannelKey:(nullable NSString *)channelKey;
- (nullable id<IZMMTSharingViewController>)newCustomSharePortControllerForSDK;
- (BOOL)notifyBTNRedirectClickedEventToSDK:(int)type param1:(nullable void*)param1 param2:(nullable void*)param2;
#endif

@end

NS_ASSUME_NONNULL_END

#endif /* IZPConfUIMgr_h */

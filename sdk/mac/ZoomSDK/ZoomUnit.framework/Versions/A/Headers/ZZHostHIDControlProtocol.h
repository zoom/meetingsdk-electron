//
//  ZZHostHIDControlProtocol.h
//  ZoomUnit
//
//  Created by javenlee.li on 2022/5/7.
//  Copyright © 2022 Zoom. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <Prism/Prism.h>

typedef enum {
    ZZHostCallStateCalling      = 0,
    ZZHostCallStateInProgress   = 1,
    ZZHostCallStateDisconnected = 2,
    ZZHostCallStateHoldOn       = 3,
    ZZHostCallStateHoldOff      = 4,
    ZZHostCallStateHookOnFail   = 5,
    ZZHostCallStateFlas         = 6
} ZZHostCallState;

typedef enum {
    ZZHostVideoStateUnmute = 0,
    ZZHostVideoStateMute   = 1,
    ZZHostVideoStateBlock  = 2,
} ZZHostVideoState;

typedef NS_ENUM(NSInteger, ZZHostOwner) {
    ZZHostOwnerMeeting = 0,
    ZZHostOwnerMeetingInvite,
    ZZHostOwnerSIP,
    ZZHostOwnerCCI,
    ZZHostOwnerClips,
};

@protocol ZZHostOwnerSource;

@protocol ZZHostHIDControlProtocol <ZMRoutableObject>

/// One source per owner; registering a new source for the same owner replaces the old one.
- (void)registerOwnerSource:(id<ZZHostOwnerSource>)source;
- (void)unregisterOwnerSource:(id<ZZHostOwnerSource>)source;
/// Call after any fact of a registered source changed (device, activity, call state, mute).
- (void)ownerSourceDidChange:(id<ZZHostOwnerSource>)source;
- (BOOL)isUsingExternalDeviceForOwner:(ZZHostOwner)owner;
/// Current mute reported by the device bound to owner; NO when no valid device is bound.
- (BOOL)isDeviceMicMutedForOwner:(ZZHostOwner)owner;
- (void)syncDeviceState;

- (void)setDeviceVideoState:(ZZHostVideoState)state;
- (BOOL)updateDefaultMicName:(nullable NSString*)micName;
- (void)registerSDKDevice:(NSString *)deviceName;
- (BOOL)isEnableHIDControl:(nullable BOOL*)isMandatory;
- (void)setEnableHIDControl:(BOOL)enable;
- (BOOL)isEnableAirpodsHIDControl:(nullable BOOL*)isMandatory;
- (void)setEnableAirpodsHIDControl:(BOOL)enable;
- (void)resetVideoHIDIfNeed;
- (void)updateDevice;
- (void)handleWebHIDConfigUpdate;
@end

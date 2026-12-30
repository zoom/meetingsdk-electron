//
//  ZZHostOwnerSource.h
//  ZoomUnit
//
//  One source per in-process HID owner (SIP, CCI, meeting invite, ...), registered
//  with ZZHostHIDControlProtocol. A source only reports its own facts, calls
//  ownerSourceDidChange: when they change, and performs the commands routed to it;
//  PT owns the cross-owner policy that decides what a shared device shows and which
//  owner handles a device button.
//

#import <Foundation/Foundation.h>
#import <ZoomUnit/ZZHostHIDControlProtocol.h>

NS_ASSUME_NONNULL_BEGIN

/// The values cross processes (ZZHostRemoteOwnerClient); never renumber or reuse them.
/// None is the zero/default value and is never routed.
typedef NS_ENUM(NSInteger, ZZHostDeviceCommand) {
    ZZHostDeviceCommandNone = 0,
    ZZHostDeviceCommandPickup = 1,
    ZZHostDeviceCommandHangup = 2,
    ZZHostDeviceCommandHold = 3,
    ZZHostDeviceCommandUnhold = 4,
    ZZHostDeviceCommandFlash = 5,
    ZZHostDeviceCommandMute = 6,
};

typedef NS_ENUM(NSInteger, ZZHostOwnerActivity) {
    ZZHostOwnerActivityIdle = 0,
    ZZHostOwnerActivityIncoming,
    ZZHostOwnerActivityInProgress,
};

@protocol ZZHostOwnerSource <NSObject>

@property (nonatomic, readonly) ZZHostOwner owner;

- (ZZHostOwnerActivity)currentActivity;
- (BOOL)holdsAudio;
/// YES when the command is meaningful to the owner in its current state, regardless of other owners.
- (BOOL)canHandleCommand:(ZZHostDeviceCommand)command;
- (void)performCommand:(ZZHostDeviceCommand)command muted:(BOOL)muted;

@optional
/// YES (default): a nil deviceName means the PT default mic. NO: a nil deviceName means no device.
@property (nonatomic, readonly) BOOL followsDefaultDevice;
@property (nonatomic, copy, readonly, nullable) NSString *deviceName;
@property (nonatomic, readonly) BOOL deviceIsBluetooth;
/// YES while the owner waits for the user to confirm a hardware-triggered leave.
- (BOOL)isConfirming;
/// Call state level the owner publishes while in progress (e.g. HoldOn, HookOnFail); nil means InProgress.
- (nullable NSNumber *)currentCallState;
/// The owner's mic mute; nil when unknown.
- (nullable NSNumber *)currentMicMuted;
/// Called on the owners that stay on a device after another owner leaves it.
- (void)peerDidLeaveDevice:(ZZHostOwner)peer;
/// Called on the owners of a device whose mute another owner changed.
- (void)deviceMicMutedDidChange:(BOOL)muted;

@end

NS_ASSUME_NONNULL_END

//
//  ZZHostRemoteOwnerClient.h
//  ZoomUnit
//
//  HID (zzhost) owner client for UI subprocesses (Meeting, Clips). PT hosts the
//  zzhost instances; the client publishes the owner's state to PT and hands
//  the device commands PT routes back to the owner. State JSON:
//  {device, callState, commands, micMuted?, confirming?, reconnecting?}.
//

#import <Foundation/Foundation.h>
#import <ZoomUnit/ZZHostOwnerSource.h>

NS_ASSUME_NONNULL_BEGIN

FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerStateKeyDevice;
FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerStateKeyCallState;
FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerStateKeyMicMuted;
FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerStateKeyConfirming;
FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerStateKeyCommands;
FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerStateKeyReconnecting;

FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerCommandKeyCommand;
FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerCommandKeyDevice;
FOUNDATION_EXPORT NSString * const ZZHostRemoteOwnerCommandKeyMuted;

/// Reads a device command received across processes; returns NO unless value is an integer NSNumber of a known command (None is rejected).
FOUNDATION_EXPORT BOOL ZZHostDeviceCommandFromValue(id _Nullable value, ZZHostDeviceCommand * _Nullable outCommand);

/// muted is meaningful only for ZZHostDeviceCommandMute.
typedef void (^ZZHostRemoteOwnerCommandHandler)(ZZHostDeviceCommand command, BOOL muted);
typedef void (^ZZHostRemoteOwnerDeviceMicMutedHandler)(BOOL muted);

@interface ZZHostRemoteOwnerClient : NSObject

- (instancetype)initWithStateKey:(NSString *)stateKey NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/// nil: the owner holds no device and PT drops it.
@property (nonatomic, copy, nullable) NSString *deviceName;
@property (nonatomic, assign) ZZHostCallState callState;
/// nil: the owner has no audio, so it neither drives nor handles the device mute.
@property (nonatomic, strong, nullable) NSNumber *micMuted;
/// YES while a hardware-triggered leave waits for the user to confirm.
@property (nonatomic, assign) BOOL isConfirming;
/// YES when the owner is torn down to rejoin the same call; PT keeps its state until the new owner publishes.
@property (nonatomic, assign) BOOL isReconnecting;
/// Commands (ZZHostDeviceCommand values) the owner handles; PT routes nothing else. Empty by default.
@property (nonatomic, copy) NSSet<NSNumber *> *supportedCommands;
@property (nonatomic, copy, nullable) ZZHostRemoteOwnerCommandHandler commandHandler;
/// Called when another owner changes the mute of the published device.
@property (nonatomic, copy, nullable) ZZHostRemoteOwnerDeviceMicMutedHandler deviceMicMutedHandler;

/// Publishes the current properties to PT.
- (void)publish;
/// Reads the published device's current mute from PT on the main thread; nil when no device is published or PT cannot read it.
- (void)queryDeviceMicMuted:(void (^)(NSNumber * _Nullable muted))completion;
/// Entry for the command path PT publishes to; ignores commands for another device.
- (void)handleCommandPayload:(nullable NSDictionary *)payload;
/// Entry for the device state path PT publishes to as {device, muted}; ignores updates for another device.
- (void)handleDeviceStatePayload:(nullable NSDictionary *)payload;

@end

NS_ASSUME_NONNULL_END

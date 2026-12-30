//
//  IZMMTAudioDeviceTester.h
//  VideoUIBridge
//

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

/// Posted on speaker test start/stop. userInfo: @{ @"active": NSNumber(BOOL) }
static NSString *const ZMMTAudioDeviceTesterSpeakerStateNotification = @"ZMMTAudioDeviceTesterSpeakerStateNotification";

@protocol IZMMTAudioDeviceRowView <NSObject>
@property (nonatomic, readonly) BOOL isMic;
@property (nonatomic, readonly, copy, nullable) NSString *deviceId;
@property (nonatomic, readonly, copy, nullable) NSString *deviceName;
@property (nonatomic, assign) BOOL checked;
@property (nonatomic, assign) BOOL testing;
@property (nonatomic, copy, nullable) void (^onTest)(id<IZMMTAudioDeviceRowView> row);
@end

@protocol IZMMTAudioDeviceTester <NSObject>


- (void)activate;
- (void)deactivate;

- (NSView *)makeMicLevelMeterView;
- (NSView *)makeSpeakerControlView;
- (NSView<IZMMTAudioDeviceRowView> *)makeDeviceRowViewWithTitle:(NSString *)title
                                                          isMic:(BOOL)isMic
                                                       deviceId:(nullable NSString *)deviceId
                                                     deviceName:(nullable NSString *)deviceName
                                                        checked:(BOOL)checked
                                                        enabled:(BOOL)enabled;

- (void)toggleSpeakerTest;
- (void)stopSpeakerTest;
- (BOOL)isSpeakerTestActive;
- (void)setSpeakerVolume:(float)volume;

- (void)startMicLevelTest;
- (void)stopMicLevelTest;
- (void)restartMicLevelTest;
- (void)restartSpeakerTest;

@end

NS_ASSUME_NONNULL_END

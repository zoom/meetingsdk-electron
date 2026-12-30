//
//  IZMMTAudioControlMgr.h
//  VideoUIBridge
//
//  Created by Javenlee.Li on 2025/4/22.
//

#ifndef IZMMTAudioControlMgr_h
#define IZMMTAudioControlMgr_h

#import <Prism/Prism.h>


@class ZMUser, ZMConfSession, ZMMTFEACDeviceInfo, ZMMicrophoneUsageInfo;
/**
 * @router ZMMTShared
 */
@protocol IZMMTAudioControlMgr <ZMRoutableObject>

- (BOOL)isValid:(ZMConfSession *)session;

- (void)stopCurrentAudioControl;

//menu
- (BOOL)isControlAudio:(ZMUser *)user;
- (void)viewAudioControl:(ZMUser *)user;
- (BOOL)canGiveupAudioControl:(ZMUser *)user;
- (BOOL)canViewAudioControl:(ZMUser *)user;
- (BOOL)canAddAudioControlGroup:(ZMUser *)user;
- (BOOL)canRemoveAudioControlGroup:(ZMUser *)user;

//Group
- (void)addAudioControlGroupConfirm:(ZMUser *)user;
- (BOOL)addAudioControlGroup:(ZMUser *)user;
- (BOOL)removeAudioControlGroup:(ZMUser *)user;

//auto
- (BOOL)canAutoStartAudioControl:(ZMUser *)user;
- (void)autoStartAudioControl:(ZMUser *)user;

//controller side
- (ZMUser *)audioControllerUser;
- (BOOL)isRemoteAudioControllingByMe:(ZMUser *)user;
- (BOOL)isAvaliableForAudioControl:(ZMUser *)user;
- (void)requestRemoteAudioControl:(ZMUser *)user;
- (void)giveUpRemoteAudioControl:(ZMUser *)user;
- (void)giveUpRemoteAudioSettingControl;
- (void)setRemoteAudioControlMic:(NSString *)deviceID;
- (void)setRemoteAudioControlSpeaker:(NSString *)deviceID;
- (void)setRemoteAudioControlMicVolume:(float)volume;
- (void)setRemoteAudioControlSpeakerVolume:(float)volume;
- (void)muteRemoteAudioControlMic:(BOOL)mute;
- (void)beginRemoteAudioControl:(ZMUser *)user;
- (void)endRemoteAudioControl:(ZMUser *)user;

//controlled side
- (ZMUser *)audioControlledUser;
- (void)approveRemoteAudioControl:(ZMUser *)user;
- (void)declineRemoteAudioControl:(ZMUser *)user;
- (void)stopRemoteAudioControl;

//callback
- (void)onRemoteUserRequestedAudioControlByAutoFEAC:(ZMUser *)user;
- (void)onRemoteUserRequestedAudioControl:(ZMUser *)user;
- (void)onRemoteUserApprovedAudioControlByAutoFEAC:(ZMUser *)user;
- (void)onRemoteUserApprovedAudioControl:(ZMUser *)user;
- (void)onRemoteUserDeclinedAudioControl:(ZMUser *)user;
- (void)onRemoteUserStopAudioControl:(ZMUser *)user;
- (void)onRemoteUserGaveUpAudioControl:(ZMUser *)user;
- (void)onRemoteUserTookOverAudioControl:(ZMUser *)user controlUser:(ZMUser *)remoteUserControllingUser;
- (void)onRemoteAudioDeviceUpdate:(ZMMTFEACDeviceInfo *)deviceInfo type:(int)updateType;
- (void)onFEACUnMuteDisabledByHost;
- (void)onAudioControlStateUpdate:(ZMUser *)user;

- (void)onAudioDeviceControlGroupOneRemoved:(ZMUser *)sender result:(BOOL)ret;
- (void)onAudioDeviceControlGroupOneAdded:(ZMUser *)sender result:(BOOL)ret;
- (void)onUserAudioDeviceControlAutoAcceptStatusChanged:(ZMUser *)sender result:(BOOL)allow;

//side panel
- (void)openAudioControlPanelUI;
- (void)closeAudioControlPanelUI;
- (BOOL)isPopupWindowEnabled;
- (void)popupWindowEnalbed:(BOOL)enable;

@end


#endif /* IZMMTAudioControlMgr_h */

//
//  ZMRemoteControlReceiveMgr.h
//  SaasBeeConfUIModule
//
//  Created by walt.li on 9/23/21.
//  Copyright © 2021 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMRCSendMgrDelegate <NSObject>
- (void)onRCSendPrivilegeChanged:(BOOL)hasPrivilege;
- (void)onRCSendGotPrivilege;
- (void)onRCSendLostPrivilege;
@end

@class ZMUser;
@class ZMShareSource;
@interface ZMRemoteControlSendMgr : NSObject

@property (nonatomic, nullable, weak)NSView  *sharingVideo;
@property (nonatomic, nullable, weak)ZMShareSource  *shareSource;
@property (weak)id<ZMRCSendMgrDelegate> rcSendDelegate;

- (void)attendeeConfigureRender:(BOOL)isControl;//[Zoom-20856]
- (void)onGrabRemoteControl;
- (void)giveUpRemoteControlPrivilege;
- (void)showRequestRemoteControlWindow;
- (void)tryCloseRequestRemoteControlWindow:(ZMShareSource *)shareSource;
- (BOOL)amIHasPrivilege;
- (BOOL)amIControlling;
- (BOOL)amIControllingAnyUser;//ZOOM-185023
- (void)ShowDeclineRemoteControlWindow;
- (void)tryCloseDeclientRemoteControlWindow:(ZMShareSource *)shareSource;
- (void)remoteControlPrivilegeChangedWithNewControlUser:(ZMUser *)inNewControlUser;
- (void)attendeeGotRemoteControlPrivilege;
- (void)attendeeLostRemoteControlPrivilege;

- (void)attendeeStartedRemoteControl;
- (void)attendeeStoppedRemoteControl;

- (BOOL)isSupportSwitchKeyboardLayout;
- (BOOL)isLocalKeyboardLayout;
- (void)setKeyboardLayoutWithLocalKeyboard:(BOOL)isLocal;
- (BOOL)setKeyboardLayoutNoTipWithLocalKeyboard:(BOOL)isLocal;
- (BOOL)isSenderSupportRequestControl;
- (void)syncRemoteControlFocusedState:(BOOL)inbFocused;
- (void)sendRCEvent:(NSEvent *)event;

- (void)refresh;
@end

NS_ASSUME_NONNULL_END

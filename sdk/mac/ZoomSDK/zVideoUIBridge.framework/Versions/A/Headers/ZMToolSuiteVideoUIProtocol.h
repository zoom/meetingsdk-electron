//
//  ZMToolSuiteVideoUIProtocol.h
//  ToolSuite
//
//  Created by Peter Xu on 2024/4/3.
//  Copyright © 2024 Zoom. All rights reserved.
//

#import <AppKit/AppKit.h>
#import <Prism/ZMRoutableObject.h>
#import <zVideoUIBridge/ZMToolSuiteVideoUIEventProtocol.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol ZMToolSuiteVideoUIProtocol <ZMRoutableObject>
@optional

- (BOOL)isAble2EnterFullscreen;
- (BOOL)enterFullScreen:(BOOL)fullScreen firstMonitor:(BOOL)firstMonitor DualMonitor:(BOOL)secondMonitor;
- (BOOL)isFullScreen:(BOOL)firstMonitor dualMonitor:(BOOL)secondMonitor;

- (BOOL)isWallViewMode;
- (BOOL)isSpeakerViewMode;
- (BOOL)isDynamicViewMode;

- (BOOL)switch2WallViewPrevOrNextPage:(BOOL)nextPage;

- (BOOL)switch2WallView;
- (BOOL)switch2AcitveSpeakerView;
- (BOOL)switch2MultiSpeakerView;

- (nullable __kindof NSWindow *)mainConfWindow;

- (BOOL)isAble2ShowJoinAudioWindow;
- (void)showJoinAudioWindow;
- (void)hideJoinAudioWindow;

- (BOOL)isAble2ShowChatWindow;
- (void)showChatWindow;
- (void)hideChatWindow;
- (BOOL)isChatShowing;

- (BOOL)isAble2ShowParticipantsWindow;
- (void)showParticipantsWindow;
- (void)hideParticipantsWindow;

- (void)showConfToolbar;
- (void)hideConfToolbar;

- (void)showFitToolbar;
- (void)hideFitToolbar;

- (void)showAuxFitToolbar;
- (void)hideAuxFitToolbar;

- (BOOL)isAble2ShowShareSettingWindow;
- (void)showShareSettingWindow;
- (void)hideShareSettingWindow;

- (BOOL)isAble2ShowShareSelectWindow;
- (void)showShareSelectWindow;
- (void)hideShareSelectWindow;

- (BOOL)isAble2ShowInviteWindow;
- (void)showInviteWindow;
- (void)hideInviteWindow;

- (BOOL)isAble2ShowVideoThumbnail;
- (void)toggleVideoThumbnail:(BOOL)show;

- (void)showSettingWindow;
- (void)hideSettingWindow;
- (BOOL)sendChat:(NSUInteger)messageType message:(NSString*)message userId:(NSUInteger)userId;
- (BOOL)startVideoFileShare:(NSString *)filePath;
- (BOOL)startAppShare:(NSArray<NSNumber *> *)appIDs;
- (BOOL)startMonitorShare:(NSArray<NSNumber *> *)monitorIDs;
- (BOOL)startAudioShare;
- (BOOL)startFrameShare;
- (BOOL)startWhiteBoardShare;
- (BOOL)sendDynamicEmojiReaction:(NSString *)emojiStr;

- (void)showConfMainWindow;

- (BOOL)startAnnotation;
- (BOOL)stopAnnotation;
- (BOOL)clearAllAnnotation;
- (BOOL)clearMySelfAnnotation;
- (BOOL)clearOthersAnnotation;

- (BOOL)isAomhostInstalled;
- (NSUInteger)getMeetingChatUnreadCount;

- (BOOL)startCameraShare;
- (BOOL)switchShareNextCamera;

- (void)registerForEventListener;
- (void)unregisterForEventListener;
- (BOOL)pinMyVideo;
- (BOOL)unPinMyVideo;
- (BOOL)toggleMyVideoPinStatus;
@end


NS_ASSUME_NONNULL_END

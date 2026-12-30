//
//  IZMFloatingVideoMgr.h
//  VideoUIBridge
//
//  Floating meeting video window. The implementation lives in
//  VideoUIEx/VideoLayoutUI/FloatingPanel. Callers use this protocol
//  instead of ZMThumbnailMgr.floatingVideoMgr.
//

#import <Foundation/Foundation.h>

@class NSScreen;

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, kZMFloatingVideoMode) {
    kZMFloatingVideoNone = 0,
    kZMFloatingVideoMini,
    kZMFloatingVideoSingle,
    kZMFloatingVideoList,
    kZMFloatingVideoWall,
    KZMFloatingVideoScreen,
    kZMFloatingVideoImmersive,
    kZMFloatingVideoTalking,
};

/**
 * @router ZMMTShared
 */
@protocol IZMFloatingVideoMgr <ZMRoutableObject>

@property (nonatomic, readonly) kZMFloatingVideoMode displayingVideoType;
@property (nonatomic, readonly) BOOL isFloatingVideoVisible;
@property (nonatomic, readonly) BOOL isUserListFloating;
@property (nonatomic, readonly) BOOL isFloatingWallViewMode;
@property (nonatomic, readonly) BOOL needShowUserInfo;
@property (nonatomic, readonly, nullable) NSScreen *floatingWindowScreen;

- (BOOL)isInFloatingModeNow;
- (kZMFloatingVideoMode)getWindowDisplayingVideoType;
- (void)updateAttendeeDisplayingVideoType;
- (BOOL)shouldEnterFloatingMode;
- (void)updateFloatingModeStatus;
- (void)updateVideoUsers;
- (void)onSwitchShowVideoWhenSharing:(BOOL)isToVideo;
- (void)onSwitchProjectorMode;
- (void)destroyAllRenders;
- (nullable NSArray *)getVideosArrayForRecording;

- (BOOL)shouldShowListButton;
- (BOOL)shouldShowWallButton;
- (void)onFloatingToggleMinimize;
- (void)onFloatingToggleSingle;
- (void)onFloatingToggleUserList;
- (void)onFloatingToggleWallView;
- (void)hideCurrentWindow;
- (void)recoverCurrentWindow;
- (void)setFloatingWindowFrameOrigin:(NSPoint)origin;

- (BOOL)scrollFloatingVideoToNextPage;
- (BOOL)scrollFloatingVideoToPreviousPage;

@end

NS_ASSUME_NONNULL_END

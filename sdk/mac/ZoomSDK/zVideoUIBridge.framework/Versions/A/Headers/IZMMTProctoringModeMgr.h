//
//  IZMMTProctoringModeMgr.h
//  VideoUIBridge
//
//  Created by Vinson Wang on 2023/4/24.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
@class ZMMTVideoViewController;
@class ZMConfSharingViewControllerBase;
@class ZMConfSession;
@class ZMUser;
@class ZMShareSource;
@protocol IZMMTProctoringSideBySideSharingViewController;

typedef NS_ENUM(NSInteger, ZMMTProctoringType) {
    ZMMTProctoringTypeNone,
    ZMMTProctoringTypeSideBySide,
    ZMMTProctoringTypeFoucsOne,
};

/**
 * @router ZMMTShared
 */
@protocol IZMMTProctoringModeMgr <ZMRoutableObject>

- (nullable ZMMTVideoViewController *)newViewControllerWithType:(ZMMTType)type;
- (nullable Class)proctoringSharingMainViewClass;
- (nullable ZMConfSharingViewControllerBase<IZMMTProctoringSideBySideSharingViewController> *)newSideBySideSharingViewController;

- (void)tryScroll2PrevPage;

- (void)tryScroll2NextPage;

- (void)onSceneDependerChanged;

- (void)stopProctoringMode;

#ifdef __cplusplus
- (void)startProctoringWithContext:(CmmProctoringModeContext)context;
#endif

- (void)updateShareFocusModeIfNeed:(ZMConfSession *)confSession;

- (void)requestToStartShareDesktop:(ZMUser *)inUser;

- (ZMMTProctoringType)getCurrentProctoringTypeByViewControllerType:(ZMMTType)viewControllerType;

@end

/**
 * @poster ZMMTEventPoster
 */
@protocol IZMMTProctoringModeProtocol <NSObject>

@optional
- (void)foucsSharingWithShareSource:(ZMShareSource *)inShareSource;
- (void)exitFoucsSharingWithShareSource:(ZMShareSource *)inShareSource;
- (void)proctoringTypeChangedWithShareSource:(ZMShareSource *)inShareSource;

@end

NS_ASSUME_NONNULL_END

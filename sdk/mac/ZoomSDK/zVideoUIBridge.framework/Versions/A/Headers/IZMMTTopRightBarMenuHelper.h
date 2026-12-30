//
//  IZMMTTopRightBarMenuHelper.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMMenu.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, ZMMTTopRightBarMenuTag) {
    ZMMTTopRightBarMenu_None,
    ZMMTTopRightBarMenu_MyView,
    ZMMTTopRightBarMenu_Standard,
    ZMMTTopRightBarMenu_Speaker,
    ZMMTTopRightBarMenu_Gallery,
    ZMMTTopRightBarMenu_Dynamic,
    ZMMTTopRightBarMenu_BestFit,
    ZMMTTopRightBarMenu_ShareContentOnly,
    ZMMTTopRightBarMenu_Immersive,
    ZMMTTopRightBarMenu_LeaveImmersive,
    ZMMTTopRightBarMenu_ProductionStudio,
    ZMMTTopRightBarMenu_ProctoringMode,

    ZMMTTopRightBarMenu_SortVideo,
    ZMMTTopRightBarMenu_SaveVideoOrder,
    ZMMTTopRightBarMenu_LoadSavedOrder,
    ZMMTTopRightBarMenu_FollowHostVideoOrder,
    ZMMTTopRightBarMenu_ResetVideoOrder,

    // "Self view options" parent item plus its three radio children.
    ZMMTTopRightBarMenu_SelfViewOptions,
    ZMMTTopRightBarMenu_SelfViewOptionHide,
    ZMMTTopRightBarMenu_SelfViewOptionShowInGallery,
    ZMMTTopRightBarMenu_SelfViewOptionFloatOverGallery,
    ZMMTTopRightBarMenu_ShowOrHideNonVideoUsers,
    ZMMTTopRightBarMenu_RemoveAllPins,
    ZMMTTopRightBarMenu_RemoveAllSpotlights,
    ZMMTTopRightBarMenu_StartOrStopIncomingVideo,

    ZMMTTopRightBarMenu_ShowOrHideMeetingTimers,

    ZMMTTopRightBarMenu_SwapVideoAndShare,
    ZMMTTopRightBarMenu_Fullscreen,

    ZMMTTopRightBarMenu_AttendeeView,
    ZMMTTopRightBarMenu_FollowHostView,
    ZMMTTopRightBarMenu_AttendeeStandard,
    ZMMTTopRightBarMenu_AttendeeSpeaker,
    ZMMTTopRightBarMenu_AttendeeGallery,
    ZMMTTopRightBarMenu_AttendeeShareContentOnly,

    ZMMTTopRightBarMenu_PairedZRRoomName,
    ZMMTTopRightBarMenu_SwitchMeetingToZR,
    ZMMTTopRightBarMenu_SwitchMyComputerOnly,
    ZMMTTopRightBarMenu_UnpairZR,

    ZMMTTopRightBarMenu_PopoutToWindow,
    ZMMTTopRightBarMenu_ChangeTheme,
    ZMMTTopRightBarMenu_SetMeetingWallpaper
};

typedef NS_ENUM(NSUInteger, ZMMTTopRightViewIconType) {
    ZMMTTopRightViewIconTypeNone,
    ZMMTTopRightViewIconTypeStandard,
    ZMMTTopRightViewIconTypeSpeaker,
    ZMMTTopRightViewIconTypeSBSSpeaker,
    ZMMTTopRightViewIconTypeBackstage,
    ZMMTTopRightViewIconTypeSideBySide,
    ZMMTTopRightViewIconTypeImmersive,
    ZMMTTopRightViewIconTypeDynamic,
    ZMMTTopRightViewIconTypeSBSDynamic,
    ZMMTTopRightViewIconTypeBestFit,
    ZMMTTopRightViewIconTypeSBSBestFit,
    ZMMTTopRightViewIconTypeGallery,
    ZMMTTopRightViewIconTypeSBSGallery,
    ZMMTTopRightViewIconTypeShareContentOnly
};

#ifdef ENABLE_ZAPP
@class ZMZAppSetMeetingViewInfo;
#endif

/**
 * @router ZMMTShared
 */
@protocol IZMMTTopRightBarMenuHelper <ZMRoutableObject>
@property (nonatomic, readonly) BOOL isViewMenuEnabled;

- (nullable ZMMenu *)getViewMenu:(ZMMTType)type;

- (BOOL)sendViewMenuAction:(ZMMTTopRightBarMenuTag)menuTag;
- (BOOL)enableAddBestFitItem;
- (BOOL)enableAddDynamicItem;
- (nullable NSImage *)topbarIconForType:(ZMMTTopRightViewIconType)type;
- (nullable NSString *)displayNameForViewIconType:(ZMMTTopRightViewIconType)type;

#ifdef ENABLE_ZAPP
- (BOOL)switchMeetingViewWithType:(ZMZAppSetMeetingViewInfo *)setMeetingViewInfo;
- (NSArray *)getMeetingViewType;
#endif

@end

NS_ASSUME_NONNULL_END

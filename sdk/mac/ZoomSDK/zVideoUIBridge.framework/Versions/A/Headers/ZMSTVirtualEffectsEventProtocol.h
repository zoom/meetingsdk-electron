//
//  ZMSTVirtualEffectsEventProtocol.h
//  ZoomSetting
//

#import <Foundation/Foundation.h>
#include <stdint.h>
#ifdef __cplusplus
#import <zPSApp/media/IPSVideo.h>
#endif

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, ZMSTVirtualEffectsEventSource) {
    ZMSTVirtualEffectsEventSourcePSApp,
    ZMSTVirtualEffectsEventSourceConf,
    ZMSTVirtualEffectsEventSourceExternal,
    ZMSTVirtualEffectsEventSourceVirtualEffectsMgr,
};

typedef NS_ENUM(NSInteger, ZMSTVirtualBackgroundDownloadResult) {
    ZMSTVirtualBackgroundDownloadResultFailed = 0,
    ZMSTVirtualBackgroundDownloadResultSuccess = 1,
    ZMSTVirtualBackgroundDownloadResultDeleted = 2,
};

/**
 * @poster ZMEventPosterBroadcast
 */
@protocol ZMSTVirtualEffectsEventProtocol <NSObject>

@optional

- (void)onFilterListChanged;

- (void)virtualBackgroundDownloadFinishedWithResult:(ZMSTVirtualBackgroundDownloadResult)result
                                                  path:(NSString *)path
                                                  GUID:(NSString *)GUID
                                                source:(ZMSTVirtualEffectsEventSource)source;

#ifdef __cplusplus
- (void)on3DAvatarEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onAnimal3DAvatarEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onCustom3DAvatarEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onPhotorealisticAvatarEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onRealisticAIAvatarEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onStylizedAIAvatarEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onVideoVirtualBkgndEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onGenerativeAIVBEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onVideoFilterEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onStudioEffectEnabledChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable;
- (void)onVideoEffectsDisabledForDeepfakeChanged:(CmmBool)disabled;

// Configuration events invalidate only the receiving module; receivers compare UI with the DB.
- (void)onDeviceHDEnabledStatusChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable mandatory:(BOOL)isMandatory;
- (void)onOriginalRatioEnabledStatusChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable mandatory:(BOOL)isMandatory;
- (void)onMirrorMyVideoEnabledStatusChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable mandatory:(BOOL)isMandatory;
- (void)onVideoAutoFramingConfigChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable mandatory:(BOOL)isMandatory;
- (void)onPoseCorrectionEnabledStatusChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable mandatory:(BOOL)isMandatory;
- (void)onPoseCorrectionFeatureSettingChanged:(ps::PSScene)scene currentEnable:(CmmBool)currentEnable mandatory:(BOOL)isMandatory;
- (void)onPoseCorrectionModelDownloaded;
- (void)onVBConfigChanged;
- (void)onVBItemsChanged;
- (void)onVirtualBackgroundAdded:(const CString &)path guid:(const CString &)guid;
- (void)onVirtualBackgroundRemoved:(const NS_ZOOM_DATA::ConfVideoBackgroundItem &)item;
- (void)onCustom3dAvatarDataUpdated:(const NS_ZOOM_DATA::Custom3DAvatarId &)avatarID;
- (void)onCustom3dAvatarListChanged;
- (void)onAnimal3dAvatarListChanged;

- (void)onFilterDataDownloaded:(const ps::PSVideoFilterSingleConfig &)config status:(CmmBool)status;
- (void)onThumbReady:(const CString &)videoPath;
- (void)onThumbError:(const CString &)videoPath error:(CmmVideoError)error errorCode:(CmmInt32)errorCode;
- (void)onVideoPlayError:(const CString &)videoPath error:(CmmVideoError)error errorCode:(CmmInt32)errorCode;
- (void)onStudioEffectDataDownloaded:(ps::PSStudioEffectCategory)category
                              config:(const ps::PSStudioEffectSingleConfig &)config
                              status:(CmmBool)status;
- (void)on3dAvatarDownloaded:(const NS_ZOOM_DATA::AvatarId &)avatarID isCustom:(CmmBool)isCustom status:(CmmBool)status;
- (void)onCustom3dAvatarElementDownloaded:(const NS_ZOOM_DATA::Custom3DAvatarElementId &)elementID status:(CmmBool)status;
- (void)onCustom3dAvatarDefaultComponentDownloaded:(CmmBool)status;
- (void)onCustom3dAvatarElementListChanged;
- (void)onPhotorealisticAvatarDownloaded:(CmmUInt32)result avatarID:(const NS_ZOOM_DATA::PhotorealisticAvatarId &)avatarID;
#endif

@end

NS_ASSUME_NONNULL_END

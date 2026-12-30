//
//  IZMMTSidecarMgr.h
//  VideoUIBridge
//
//  Copyright © 2026 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, ZMCTAStatusType) {
    ZMCTAStatusType_Activate,
    ZMCTAStatusType_Deactivate,
    ZMCTAStatusType_Create,
    ZMCTAStatusType_Edit,
    ZMCTAStatusType_Delete,
};

typedef NS_ENUM(NSInteger, ZMDocStatusType) {
    ZMDocStatusType_Create,
    ZMDocStatusType_Delete,
    ZMDocStatusType_Update,
};

typedef NS_ENUM(NSInteger, ZMSpeakerStatusType) {
    ZMSpeakerStatusType_Create,
    ZMSpeakerStatusType_Delete,
    ZMSpeakerStatusType_Edit,
};

/**
 * @router ZMMTShared
 */
@protocol IZMMTSidecarMgr <ZMRoutableObject>
- (BOOL)isSidecarButtonNeedShow;
- (BOOL)isSidecarShowing;
- (void)showSidecar;
- (void)closeSidecar;
- (void)dockSidecar;
- (BOOL)popupSidecar;
- (void)openCTA;
- (void)userCloseTip;
- (void)showSidecarTipIfNeed;
- (void)closeAlertIfNeed;
- (void)onSwitchSilentMode:(BOOL)toSilent;
- (void)initSidecarInfo;
- (void)onConfReady;
- (void)onHostCoHostChanged;

- (void)onRequestCTAUrlResult:(BOOL)result url:(NSString *)url;
- (void)onRequestResourceUrlResult:(BOOL)result url:(NSString *)url;
- (void)downloadResourceFileDone:(BOOL)result requestId:(NSString *)requestId savedPath:(NSString *)path;
- (void)downloadResourceFileProgress:(NSString *)requestId progressing:(double)prog total:(double)tot;
- (void)onActivateCTAItemListChanged:(NSDictionary *)activeItems deactiveItems:(NSDictionary *)deactiveItems;
- (void)onActivateDocumentItemListChanged:(NSDictionary *)activeItems;
- (void)onActivateSpeakerItemListChanged:(NSArray *)activeItems;
- (void)onRecvCTAUpdateMessage:(NSString *)ctaId action:(ZMCTAStatusType)actionType;
- (void)onRecvDocumentUpdateMessage:(NSString *)docId action:(ZMDocStatusType)actionType;
- (void)onRecvSpeakerUpdateMessage:(NSString *)speakerId action:(ZMSpeakerStatusType)actionType;
@end

NS_ASSUME_NONNULL_END

//
//  IZMMTDynamicViewMgr.h
//  VideoUIBridge
//
//  Created by Amanda Souriyamath on 1/4/24.
//

#ifndef IZMMTDynamicViewMgr_h
#define IZMMTDynamicViewMgr_h

@class ZMMTCustomRecordingInfo;

@protocol IZMMTDynamicViewController <ZMRoutableObject>
- (BOOL)isDualMode;
- (NSArray<ZMMTCustomRecordingInfo *> *)getRecordingInfoArray;
- (NSArray<ZMUser *> *)getThumbnailUsers;
- (void)updateVideoUsers;
- (void)updateThumbnailViewMaxCount:(BOOL)delayUpdate;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTDynamicViewMgr <ZMRoutableObject>
- (ZMMTVideoViewController<IZMMTDynamicViewController> *)newViewControllerWithType:(ZMMTType)type;
@end

/**
 * @poster ZMMTEventPoster
 */
@protocol ZMMTDynamicChangesProtocol <NSObject>
-(void)onDynamicActiveUserChanged;
@end
#endif /* IZMMTDynamicViewMgr_h */

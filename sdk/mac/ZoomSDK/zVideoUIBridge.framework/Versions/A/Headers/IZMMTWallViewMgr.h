//
//  IZMMTWallViewMgr.h
//  VideoUIBridge
//
//  Created by Devl on 2022/11/1.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTBaseVideoCellView;

@protocol IZMMTWallViewController <ZMRoutableObject>
@property (nonatomic, readonly) BOOL isDragging;
- (BOOL)isWallViewMode;
- (NSUInteger)totalPageNumber;
- (NSUInteger)currentPageNumber;
- (NSUInteger)currentPageUserCount;
- (BOOL)canScroll2PrevPage;
- (BOOL)canScroll2NextPage;
- (void)onScroll2PrevPage;
- (void)onScroll2NextPage;
- (void)tryScroll2PrevPage;
- (void)tryScroll2NextPage;
- (NSArray<ZMUser *> *)getUserIDsForReceiving;
- (NSArray<ZMUser *> *)getUsersForSave;
- (void)updateArrowButton;
- (void)cancelMouseDragIfNeed;
- (void)setGalleryPage:(NSUInteger)galleryPage;
- (NSArray *)getVideoArrayForRecording;
- (BOOL)enableCropForRecordingVideoView:(ZMMTBaseVideoCellView *)videoView;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTWallViewMgr <ZMRoutableObject>
- (ZMMTVideoViewController<IZMMTWallViewController> *)newViewControllerWithType:(ZMMTType)type;
- (nullable ZMMTVideoViewController<IZMMTWallViewController> *)getViewControllerWithType:(ZMMTType)type;
@property (nonatomic, readonly) BOOL isDragging;
@property (nonatomic, readonly) NSArray<ZMUser*> *usersForSave;
- (void)tryScroll2NextPage;
- (void)tryScroll2PrevPage;
@end

NS_ASSUME_NONNULL_END

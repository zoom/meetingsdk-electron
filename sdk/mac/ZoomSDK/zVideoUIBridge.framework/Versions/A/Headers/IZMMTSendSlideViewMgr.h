//
//  IZMMTSendSlideViewMgr.h
//  VideoUIBridge
//

#ifndef IZMMTSendSlideViewMgr_h
#define IZMMTSendSlideViewMgr_h

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/IZMMTSharingViewController.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMMTSendSlideViewController <IZMMTSharingViewController>
- (void)startSendingDocumentShare;
- (void)stopSendingDocumentShare;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTSendSlideViewMgr <ZMRoutableObject, ZMMTForceUpdateProtocol>
- (id<IZMMTSendSlideViewController>)newViewControllerWithType:(ZMMTType)type;

- (void)onMyCameraCaptureSizeRatioChanged:(CGFloat)fWidth2Height;
- (void)onMyVideoStatusChanged;
- (BOOL)isAble2HideToolbar;
@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTSendSlideViewMgr_h */

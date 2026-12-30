//
//  IZMMTSimuliveViewMgr.h
//  VideoUIBridge
//
//  Created by Devl on 2023/5/6.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMUser;

@protocol IZMMTSimuliveViewController <NSObject>
@property (nonatomic, assign) NSEdgeInsets paddingRatio;//0~1
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTSimuliveViewMgr <ZMRoutableObject>
- (nullable ZMMTVideoViewController<IZMMTSimuliveViewController> *)newViewControllerWithType:(ZMMTType)type;

@end

/**
 * @poster ZMMTEventPoster
 */
@protocol ZMMTSimuliveStatusSinkProtocol <NSObject>
@optional
- (void)onSimuliveWebinarAutoReplyStatusChanged:(BOOL)autoReply replyText:(NSString *)replyText;
- (void)onSimuliveMasterVideoPlayerChanged:(uint32_t)originalUJID nowUJID:(uint32_t)nowUJID;
- (void)onSimuliveStartFailed;
@end

NS_ASSUME_NONNULL_END

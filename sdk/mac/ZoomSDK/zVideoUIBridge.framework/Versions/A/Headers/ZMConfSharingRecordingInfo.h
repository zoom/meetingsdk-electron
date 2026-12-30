#import <Foundation/Foundation.h>

@class ZMUser, ZMShareSource, ZMMTVideoMask;

NS_ASSUME_NONNULL_BEGIN

@interface ZMConfSharingRecordingInfo : NSObject
#ifdef __cplusplus
@property (readonly) ZMUser *zmUser;//for video, share
@property (readonly) ZMShareSource *zmShareSource;//for share
#endif
@property (readonly) uint8_t userType;
@property (readonly) uint32_t index;//for image, default is 0
@property (readonly) NSRect viewRect;//for image, video
@property (readonly) NSRect asRect;//for share
@property (readonly) NSRect asDesRect;//for share
@property (readonly) BOOL isImageInfo;
@property (readonly) BOOL isShareInfo;
@property (readonly) BOOL isVideoInfo;
@property (nonatomic, strong) ZMMTVideoMask *videoMask;

+ (instancetype)imageInfo:(NSRect)rect index:(uint32_t)index;
#ifdef __cplusplus
+ (instancetype)shareInfo:(NSRect)rect destRect:(NSRect)destRect shareSource:(ZMShareSource *)shareSource;
+ (instancetype)videoInfo:(NSRect)rect user:(ZMUser *)user;
#endif
@end

@interface NSArray (ZMConfSharingRecordingInfo)
- (BOOL)isDefaultLayoutInSharingRecordingInfo;
@end
NS_ASSUME_NONNULL_END

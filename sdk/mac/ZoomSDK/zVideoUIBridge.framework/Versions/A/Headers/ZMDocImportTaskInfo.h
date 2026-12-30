//
//  ZMDocImportTaskInfo.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMDocImportTypes.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMDocImportTaskInfo : NSObject

@property (nonatomic, assign) ZMDocImportState state;
@property (nonatomic, assign) uint64_t uploadedBytes;
@property (nonatomic, assign) uint64_t totalBytes;
@property (nonatomic, assign) BOOL hasEstimate;
@property (nonatomic, assign) uint32_t etaSeconds;
@property (nonatomic, copy, nullable) NSString *fileId;
@property (nonatomic, assign) uint32_t errorCode;
@property (nonatomic, copy, nullable) NSString *errorMessage;

@end

NS_ASSUME_NONNULL_END

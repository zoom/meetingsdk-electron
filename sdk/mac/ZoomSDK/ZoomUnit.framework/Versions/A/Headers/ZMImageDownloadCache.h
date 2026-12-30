#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

typedef NSImage * _Nullable (^ZMImageDownloadDecoder)(NSData * _Nullable data);
// Call load and cancel on the main thread. An image may be followed by a refresh; finished marks the final callback.
typedef void (^ZMImageDownloadResult)(NSImage * _Nullable image, BOOL finished);

@interface ZMImageDownloadCache : NSObject
- (instancetype)initWithURL:(NSString *)url cachePath:(nullable NSString *)cachePath version:(NSString *)version maxBytes:(NSUInteger)maxBytes decoder:(ZMImageDownloadDecoder)decoder;
- (void)loadWithResult:(ZMImageDownloadResult)result;
- (void)cancel;
@end

NS_ASSUME_NONNULL_END

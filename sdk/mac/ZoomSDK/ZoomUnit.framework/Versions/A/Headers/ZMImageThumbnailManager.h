//
//  ZMImageThumbnailManager.h
//  ZoomUnit
//

#import <AppKit/AppKit.h>

NS_ASSUME_NONNULL_BEGIN

typedef void (^ZMImageThumbnailCompletion)(NSImage *_Nullable image);

/// Shared ImageIO-backed thumbnail loader for file-backed images.
@interface ZMImageThumbnailManager : NSObject

+ (instancetype)sharedInstance;

/// Returns a cached image, or nil when the requested thumbnail is not cached.
- (nullable NSImage *)cachedThumbnailAtPath:(NSString *)path
                              maxPixelSize:(NSUInteger)maxPixelSize;

/// Synchronously returns a cached thumbnail or generates one on the calling thread.
/// A maxPixelSize of 0 returns the original image without thumbnail generation.
/// Callers should not use this method on the main thread for a cache miss.
- (nullable NSImage *)thumbnailAtPath:(NSString *)path
                         maxPixelSize:(NSUInteger)maxPixelSize;

/// Loads a thumbnail without blocking the caller. Completion is always invoked on the main thread.
/// A maxPixelSize of 0 returns the original image without thumbnail generation.
- (void)thumbnailAtPath:(NSString *)path
           maxPixelSize:(NSUInteger)maxPixelSize
             completion:(ZMImageThumbnailCompletion)completion;

@end

NS_ASSUME_NONNULL_END

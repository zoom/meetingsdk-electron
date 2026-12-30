//
//  ZMChatComponentZoomKitExtensions.h
//  zChatComponent
//

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

@interface NSArray <__covariant ObjectType> (ChatComponentZoomKit)
- (nullable NSArray *)minusWithArray:(nullable NSArray *)array;
@end

@interface NSAttributedString (ChatComponentZoomKit)
- (NSAttributedString *)zm_attributedStringByAppendingString:(NSString *)string;
@end

@interface NSDate (ChatComponentZoomKit)
- (NSDate *)getSameDayZeroHour:(NSDate *)theDate;
@end

@interface NSDictionary (ChatComponentZoomKit)
- (nullable NSArray *)arrayForKey:(NSString *)key;
@end

@interface NSImage (ChatComponentZoomKit)
+ (BOOL)isValidImagePath:(NSString *)imagePath;
+ (nullable NSString *)compressSaveImage:(NSImage *)inImage;
- (BOOL)saveAsJPGtoPath:(NSString *)path;
- (NSImage *)imageByApplyingAlpha:(CGFloat)alpha;
@end

@interface NSString (ChatComponentZoomKit)
/// This method will give user a chance to choose a download directory when the default download directory is unavailable.
+ (void)preparedFileInfoAtDownloadDirectoryWithName:(NSString *)fileName completion:(void (^)(NSDictionary *fileInfo, BOOL isCustomFilePath))completion;
@end

@interface NSView (ChatComponentZoomKit)
- (void)addFixedConstraintWithSize:(NSSize)size;
@end

NS_ASSUME_NONNULL_END

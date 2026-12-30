//
//  NSString+ZoomMsgUI.h
//  ZoomMsgUI
//
//  Created by Groot Ding on 2022/4/27.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface NSString (ZoomMsgUI)

- (BOOL)hasPrefixCaseInsensitive:(NSString *)str;
- (nullable NSImage *)asImageWithAttributes:(NSDictionary<NSAttributedStringKey, id> *_Nullable)attributes;
- (NSString *)stringByReplaceNewlineAndParagraphWithString:(NSString *)string;

- (NSString *)replaceTWFlagEmojiIfNeed;

// ZOOM-197508
- (NSString *)rectifyInvaildCharInFileName;

- (BOOL)checkFileNameBlock;

- (BOOL)isDeeplink;

- (nullable NSImage *)checkImageBase64DataFormat;

- (NSAttributedString *)zmAttributedStringFromHTMLString;

@end

@interface NSMutableString (ZoomMsgUI)
- (void)mutableReplaceTWFlagEmojiIfNeeded;
@end

NS_ASSUME_NONNULL_END

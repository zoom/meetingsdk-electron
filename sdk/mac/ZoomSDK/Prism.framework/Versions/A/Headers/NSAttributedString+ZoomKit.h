//
//  NSAttributedString+ZoomKit.h
//  ZCommonUI
//
//  Created by Huxley on 2018/4/11.
//  Copyright © 2018 zoom. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

extern NSString* const kPhoneNumber;
extern NSString* const kMeetingNumber;
extern NSString* const kHostJoinZak;
extern NSString* const ZMLinkAttributeName;
extern NSString* const ZMAXRoleAttributeName;
extern NSString* const ZMTargetAttributeName;
extern NSString* const ZMActionAttributeName;

@interface NSAttributedString (ZoomKit)

+ (instancetype)attributedStringWithString:(NSString *)str attributes:(nullable NSDictionary *)attrs;

+ (instancetype)hyperlinkWithString:(NSString *)string link:(id)link;

- (nullable NSArray *)getRectsByGlyphRange:(NSRange)glyphRange textContainer:(NSTextContainer *)textContainer;

- (NSRect)getRectByGlyphIndex:(NSInteger)index textContainer:(NSTextContainer *)textContainer;

- (NSRange)getSameAttributeRangeWithIndex:(NSUInteger)index attributeKey:(NSString *)attributeKey value:(id)value;

- (NSUInteger)charIndexWithPoint:(NSPoint)point textContainer:(NSTextContainer *)textContainer;

/// Returns new string where all new-line style characters (e.g., CRLF, paragraph separator, etc.) are replaced
/// with the given character replacement.
///
/// - Parameter replacement: The character to replace the newline-style characters with.
///
/// - Returns: A new attributed string with the newline characters replaced.
- (NSAttributedString *)stringByReplacingNewlinesWithCharacter:(unichar)replacement;
- (NSAttributedString *)stringByReplacingNewlinesWithString:(NSString *)replacement;

- (CGFloat)getParagraphTailIndentInLocatioin:(NSInteger)location;


//will call zm_attributedSubstringTruncatedToLines:maxLayoutWidth:appendEllipsis:textContainer:
//appendEllipsis NO
- (NSAttributedString *)zm_attributedSubstringTruncatedToLines:(NSUInteger)lines
                                                maxLayoutWidth:(CGFloat)maxWidth
                                                 textContainer:(NSTextContainer *)textContainer API_AVAILABLE(macos(10.11));

/// Returns an attributed substring of the receiver that is truncated to contain
/// at most the specified lines.
///
/// - Parameters:
///   - lines: Number of maximum lines the substring can contain.
///   - maxWidth: The maximum width used to constrain the text layout.
///   - textContainer: A reference text container for layout.
///   - appendEllipsis: will display ...
- (NSAttributedString *)zm_attributedSubstringTruncatedToLines:(NSUInteger)lines
                                                maxLayoutWidth:(CGFloat)maxWidth
                                                appendEllipsis:(BOOL)appendEllipsis
                                                 textContainer:(nonnull NSTextContainer *)textContainer API_AVAILABLE(macos(10.11));

- (NSRect)zm_boundingRectWithMaxLayoutWidth:(CGFloat)maxWidth
                      numberOfLineFragments:(NSUInteger * _Nullable)outNumberOfLineFragments
                              textContainer:(NSTextContainer *)textContainer API_AVAILABLE(macos(10.11));


- (BOOL)isEmptyOrSpacesOnly;

//support link
@property(readonly, assign) BOOL containHyperlinks;
@end
NS_ASSUME_NONNULL_END

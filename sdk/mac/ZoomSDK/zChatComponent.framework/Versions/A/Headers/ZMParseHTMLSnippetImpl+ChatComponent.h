#import <Prism/ZMParseHTMLSnippetImpl.h>
#import <zChatComponent/ZMImageNode.h>

NS_ASSUME_NONNULL_BEGIN
@interface ZMParseHTMLSnippetImpl (ChatComponent)
+ (nullable NSArray<ZMImageNode *> *)parseHTMLImage:(nonnull NSString *)htmlString;
@end
NS_ASSUME_NONNULL_END

//
//  ZMUtil+ChatComponent.h
//  zChatComponent
//

#import <Prism/ZMUtil.h>

@interface ZMUtil (ChatComponent)

//change key event to mouse event, change menu location
+ (NSEvent*)zmEventWithEvent:(NSEvent*)inOldEvent newLocation:(NSPoint)inNewLocation;

+ (NSString *)getFileIntegrationTypeString:(NSInteger)fileIntegrationType defaultRetString:(NSString *)retString;
+ (NSSize)threadSafe_sizeForWidth:(CGFloat)width height:(CGFloat)height attributedString:(NSAttributedString *)attributedString;
+ (NSString *)clipString:(NSString *)string limitHeight:(CGFloat)limitHeight limitWidth:(CGFloat)limitWidth attribute:(NSDictionary *)attr isMyNote:(BOOL)isMyNote;
+ (NSSize)calculateAttributeString:(NSAttributedString *)string maxWidth:(CGFloat)maxWidth textContainer:(NSTextContainer *)textContainer isBotFieldMessage:(BOOL)isBotField;
+ (NSSize)calculateAttributeString:(NSAttributedString *)string maxWidth:(CGFloat)maxWidth textContainer:(NSTextContainer *)textContainer;
+ (NSSize)calculateAttributeString:(NSAttributedString *)string maxWidth:(CGFloat)maxWidth textContainer:(NSTextContainer *)textContainer maxLine:(NSInteger)maxLine;

+ (NSMutableArray*)parseHTTPURLs:(NSAttributedString*)inMsg;
+ (NSData*)getPicPreviewDateWithPath:(NSString*)filePath;

@end

//
//  IZMMTVideoRenderTranslatingTagView.h
//  zVideoUIBridge
//

#ifndef IZMMTVideoRenderTranslatingTagView_h
#define IZMMTVideoRenderTranslatingTagView_h

#import <zVideoUIBridge/ZMMTVideoTheme.h>

typedef NS_ENUM(NSUInteger, ZMMTVoiceTranslationTagType)
{
    ZMMTVoiceTranslationTagTypeIconOnly = 0,
    ZMMTVoiceTranslationTagTypeIconAndLabel,
};

@protocol IZMMTVideoRenderTranslatingTagView <ZMRoutableObject>
@property (nonatomic, assign) ZMMTVideoSizeType videoSizeType;
- (void)updateViewWithType:(ZMMTVoiceTranslationTagType)type;
@end

#endif /* IZMMTVideoRenderTranslatingTagView_h */

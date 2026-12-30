//
//  ZMReactionContainarView.h
//  zChatComponent
//

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMReactionContainarView : NSView
{
    NSUInteger _maxLineNum; //start from 0
}
@property IBInspectable CGFloat spacing;
@property(nonatomic, retain, nullable) NSView* anchorView;
@property(nonatomic, retain, nullable) NSView* tailView;
@property(nonatomic, assign) NSSize  expSize;
@property(nonatomic, assign) CGFloat lineBreakMaxWidth;
@end

NS_ASSUME_NONNULL_END

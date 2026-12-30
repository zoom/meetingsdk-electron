#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMColorSearchField : NSSearchField

@property(nullable, nonatomic, retain) NSColor *tintColor;
@property(nullable, retain)IBInspectable NSColor* borderColor;
@property(nullable, retain)IBInspectable NSColor* activeBorderColor;

@end

NS_ASSUME_NONNULL_END

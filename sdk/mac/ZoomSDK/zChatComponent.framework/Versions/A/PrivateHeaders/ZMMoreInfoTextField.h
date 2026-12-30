#import <Prism/ZMTextField.h>

NS_ASSUME_NONNULL_BEGIN

extern const NSNotificationName ZMMoreButtonDidClick;
@interface ZMMoreInfoTextFieldCell : ZMTextFieldCell
@end

@interface ZMMoreInfoTextField : ZMTextField{
    BOOL _isPopUp;
}
@end

NS_ASSUME_NONNULL_END

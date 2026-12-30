//
//  ZMWebErrorView.h
//  zChatComponent
//

#import <ZoomUnit/ZoomUnit.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMWebErrorView : ZMBaseView

- (instancetype)initWithTarget:(id)target
                         title:(NSString*)title
                 refreshAction:(SEL)refreshAction
                  reportAction:(nullable SEL)reportAction;

- (instancetype)initWithTarget:(id)target
                         title:(NSString*)title
                  refreshTitle:(nullable NSString*)refreshTitle
                 refreshAction:(SEL)refreshAction
                  reportAction:(nullable SEL)reportAction;

@property (nonatomic, assign) NSInteger errorCode;

@property (nonatomic, assign) NSString* stringInformation;

@property (nonatomic, strong, readonly, nullable) ZMButton *refreshButton;

@end

NS_ASSUME_NONNULL_END

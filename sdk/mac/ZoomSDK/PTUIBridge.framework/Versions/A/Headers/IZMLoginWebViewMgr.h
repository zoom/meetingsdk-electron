#import <Cocoa/Cocoa.h>
#import <ZoomUnit/ZoomUnit.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMBaseViewController;

@protocol IZMLoginSignUpViewController <NSObject>
@property (nonatomic, copy, nullable) NSString *source;
- (BOOL)canShowExitFreeTrialAlert;
- (void)showExitFreeTrialAlert;
@end

@protocol IZMLoginSSOEmbedWebViewWindow <NSObject>
- (void)openSSOUrl:(NSURL *)url;
- (void)closeWebWindow;
@end

/**
 * @router ZMShared
 */
@protocol IZMLoginWebViewMgr <ZMRoutableObject>
- (nullable ZMBaseViewController<IZMLoginSignUpViewController> *)createSignUpViewController;
- (nullable NSWindow<IZMLoginSSOEmbedWebViewWindow> *)createSSOEmbedWebViewWindow;
@end

NS_ASSUME_NONNULL_END

//
//  IZMFilePickerAppMgr.h
//  zVideoUIBridge
//

#import <Cocoa/Cocoa.h>
#import <ZoomUnit/ZPZAppAdapter.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMRoutableObject;
@class ZMCaptureModel;
@class ZPShareSelectThirdPartyInfo;
@protocol IZMFilePickerApp;

@protocol IZMFilePickerAppDelegate <NSObject>
@optional
- (void)onFilePickerStartShare:(id<IZMFilePickerApp>)app
                         model:(ZMCaptureModel *)model
               isCollaboration:(BOOL)isCollaboration;
- (ZMZAppPromptShareStatusCode)onCheckCanStartShare:(id<IZMFilePickerApp>)app;
- (void)backToLegacyShare;
@end

@protocol IZMFilePickerApp <NSObject>
@property (nonatomic, weak, nullable) id<IZMFilePickerAppDelegate> delegate;
@property (nonatomic, strong) NSView *containerView;
@property (nonatomic, readonly) BOOL isCollaborate;
@property (nonatomic, readonly) ZMFilePickerItemType itemType;
@property (nonatomic, readonly, nullable) ZPShareSelectThirdPartyInfo *docInfo;

- (void)onSelectPickerType:(ZMFilePickerItemType)type scene:(ZMFilePickerScene)scene;
- (void)shareAppByURL:(NSURL *)url
       isCollaboration:(BOOL)isCollaboration
             fileName:(NSString *)fileName
              appName:(NSString *)appName
    completionHandler:(void (^)(ZMZAppPromptShareStatusCode statusCode))completionHandler;
- (void)cleanUp;
- (void)backToLegacyShare;
- (void)closeWebView;
- (nullable NSString *)getWebViewID;
- (void)hiddenWebView;
- (void)resizeWebview:(NSSize)size;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMFilePickerAppMgr <ZMRoutableObject>
- (nullable id<IZMFilePickerApp>)createFilePickerApp;
@end

NS_ASSUME_NONNULL_END

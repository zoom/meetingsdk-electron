//
//  IZMSidePanelWebBridge.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, ZMSidePanelKind) {
    ZMSidePanelKindNone,
    ZMSidePanelKindPoll,
    ZMSidePanelKindUnifyWebView,
    ZMSidePanelKindAISalesAssist,
    ZMSidePanelKindNewMeetingInfo,
    ZMSidePanelKindIncomingStream,
    ZMSidePanelKindMediaStream,
    ZMSidePanelKindMoreFeatures,
    ZMSidePanelKindSidecar,
    ZMSidePanelKindClinicalNote,
    ZMSidePanelKindCertifications,
    ZMSidePanelKindAIC,
};

@protocol IZMSidePanelWebTarget <NSObject>

- (BOOL)needShowCloseButtonInWebView;
- (BOOL)needShowPopupButtonInWebView;
- (BOOL)needShowPopinButtonInWebView;
- (BOOL)needShowTitleFieldInWebView;
- (BOOL)isShowingAsPopupWindow;
- (void)close:(nullable id)sender;
- (void)popup:(nullable id)sender;
- (void)popin:(nullable id)sender;

@end

@protocol IZMSidePanelWebBridge <NSObject>

- (void)registerWebViewWithGuid:(nullable NSString *)webViewGuid kind:(ZMSidePanelKind)kind;
- (void)unregisterWebViewWithGuid:(nullable NSString *)webViewGuid;
- (void)attachItem:(id<IZMSidePanelWebTarget>)item kind:(ZMSidePanelKind)kind;
- (void)detachItem:(id<IZMSidePanelWebTarget>)item kind:(ZMSidePanelKind)kind;
- (nullable id<IZMSidePanelWebTarget>)itemForWebViewGuid:(nullable NSString *)webViewGuid;
- (void)notifyStatusChangedByKind:(ZMSidePanelKind)kind;

@end

NS_ASSUME_NONNULL_END

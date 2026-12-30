
#import <Foundation/Foundation.h>

typedef NS_ENUM(NSInteger, ZMCefDesktopMediaSourceType) {
    ZMCefDesktopMediaSourceTypeNone = 0,
    ZMCefDesktopMediaSourceTypeScreen = 1,
    ZMCefDesktopMediaSourceTypeWindow = 2,
};

typedef struct {
    ZMCefDesktopMediaSourceType type;
    long long id;
    BOOL audioShare;
} ZMCefDesktopMediaSource;

// CEF getDisplayMedia() screen picker result. |source.type| is
// ZMCefDesktopMediaSourceTypeNone when the user cancels.
typedef void (^ZMCefScreenPickerCompletion)(ZMCefDesktopMediaSource source);

@protocol ZMUnifyWebViewSharedProtocol <NSObject>

- (NSString *)languageCode;

// MARK: - Screenshot
// Shared entry point for WebView screenshot requests. The implementation
// selects the PT or standalone Meeting host for the current process.
- (void)startScreenShot:(NSString *)requestId
        hideMainWindow:(BOOL)hideMainWindow
  compressImageIntensity:(NSInteger)compressImageIntensity
            webViewGUID:(NSString *)webViewGUID;

@end

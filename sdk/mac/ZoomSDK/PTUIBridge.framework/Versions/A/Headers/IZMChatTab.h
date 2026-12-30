#import <PTUIBridge/IZMMainTabsData.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMChatTab <ZMBaseTabsDataProtocol>

@property (nonatomic, assign) BOOL isShowingBanner;
@property (nonatomic, readonly) NSInteger navigationSelectedSidebarTabType;

- (NSDictionary *)currentSessionInfo;
- (void)openSession:(NSString *)sessionID;
- (void)updateRoundedCornerStyles;
- (BOOL)isViewVisible;
- (BOOL)shouldShowScreenShot;
- (void)startSearchChat;
- (void)onSipCallRegisterResult:(BOOL)isRegister;

@end

NS_ASSUME_NONNULL_END

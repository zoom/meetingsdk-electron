#import <Foundation/Foundation.h>
#import <Prism/ZMRoutableObject.h>
#import <zVideoUIBridge/ZMUIConstants.h>

@class ZMConfSession;

NS_ASSUME_NONNULL_BEGIN

/** @router ZMMTShared */
@protocol IZMDialInPadMgr <ZMRoutableObject>
- (void)resetDialNameWithId:(ZMUserID)userID confSession:(ZMConfSession *)confSession;
- (void)showDialInPadWindow;
- (void)closeDialInPadWindow;
- (void)userLeftById:(ZMUserID)userID confSession:(ZMConfSession *)confSession;
- (BOOL)isVisible;
@end

NS_ASSUME_NONNULL_END

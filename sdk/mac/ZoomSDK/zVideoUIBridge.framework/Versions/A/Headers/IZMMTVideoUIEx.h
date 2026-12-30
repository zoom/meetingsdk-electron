//
//  IZMMTVideoUIEx.h
//  VideoUIBridge
//
//  Created by Francis Zhuo on 2026/10/21.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMMTVideoUIEx <NSObject>

/// Conference is ready. VideoUI calls this; VideoUIEx relays it to its submodules (e.g. UnifyWebView).
/// If VideoUIEx is not loaded there is no implementer, so ZMSharedFor returns nil and the call is a no-op.
- (void)onConfReady;

@end

NS_ASSUME_NONNULL_END

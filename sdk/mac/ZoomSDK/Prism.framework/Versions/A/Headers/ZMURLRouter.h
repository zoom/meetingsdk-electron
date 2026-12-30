//
//  ZMURLRouter.h
//  ZCommonUI
//
//  Created by groot.ding on 23/09/2020.
//  Copyright © 2020 zoom. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMURLRouterProtocol <NSObject>

/// Opens the given URL and returns whether this router handled it.
- (BOOL)openURL:(NSString *)url;
/// Returns the first path components this router handles for internal `zm://` URLs.
- (nullable NSArray <NSString *> *)urlFirstComponents;
@optional
/// Returns whether this router should take precedence for an internal `zm://` URL.
/// This check is performed before matching `urlFirstComponents`.
- (BOOL)prioritizeWithURL:(NSString*)url;
/// Returns whether this router handles a URL that does not use the internal `zm://` scheme.
- (BOOL)checkHandleURL:(NSString *)url;

@end

@interface ZMURLRouter : NSObject <ZMURLRouterProtocol>

+ (instancetype)sharedInstance;

+ (void)releaseInstance;

- (void)registerURLRouter:(id <ZMURLRouterProtocol>)router key:(NSString *)key;

- (void)unregisterURLRouterByKey:(NSString *)key;

@end

NS_ASSUME_NONNULL_END

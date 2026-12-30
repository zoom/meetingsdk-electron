//
//  ZMPopOutWindowContext.h
//  PTUIBridge
//
//  Created by Devl on 11/02/2026.
//  Copyright © 2026 Zoom. All rights reserved.
//

#import <AppKit/AppKit.h>
#import <PTUIBridge/ZMTabDefineHeader.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMPopOutWindowContext : NSObject

@property (nonatomic, assign, readonly) ZMMainTabsType tabType;
@property (nonatomic, copy, readonly) NSString *identifier;
@property (nonatomic, copy, nullable) NSString *title;
@property (nonatomic, assign) NSPoint windowOrigin;

+ (instancetype)contextWithTabType:(ZMMainTabsType)tabType identifier:(NSString *)identifier;
- (instancetype)initWithTabType:(ZMMainTabsType)tabType identifier:(NSString *)identifier NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;

@end

@interface ZMPopOutWebViewOptions : NSObject

@property (nonatomic, copy, nullable) NSString *title;
@property (nonatomic, copy, nullable) NSString *processName;
@property (nonatomic, copy, nullable) NSString *userAgentSuffix;
@property (nonatomic, assign) BOOL zoomControlEnabled;

@end

NS_ASSUME_NONNULL_END

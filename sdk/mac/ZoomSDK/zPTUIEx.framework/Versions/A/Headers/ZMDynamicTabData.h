//
//  ZMDynamicTabData.h
//  zChatUI
//
//  Created by Devl on 10/09/2026.
//  Copyright © 2026 Zoom. All rights reserved.
//

#import <AppKit/AppKit.h>

@class PrismImage;

NS_ASSUME_NONNULL_BEGIN

typedef NS_OPTIONS(NSUInteger, ZMDynamicTabDataChange) {
    ZMDynamicTabDataChangeNone = 0,
    ZMDynamicTabDataChangeMetadata = 1 << 0,
    ZMDynamicTabDataChangeIconSources = 1 << 1,
};

@interface ZMDynamicTabData : NSObject

@property (nonatomic, copy, readonly) NSString *tabId;
@property (nonatomic, copy, readonly) NSString *name;
@property (nonatomic, copy, readonly) NSString *appId;

@property (nonatomic, copy, nullable, readonly) NSString *lightIconUrl;
@property (nonatomic, copy, nullable, readonly) NSString *darkIconUrl;
@property (nonatomic, strong, nullable, readonly) PrismImage *appearanceIcon;
@property (nonatomic, strong, nullable, readonly) NSImage *selectedIcon;
@property (nonatomic, strong, readonly) NSImage *tabIcon;

@property (nonatomic, strong, nullable, readonly) NSImage *zAppIcon;
@property (nonatomic, copy, nullable, readonly) NSString *zAppGreyUrl;
@property (nonatomic, assign, readonly) BOOL zAppIconReady;
@property (nonatomic, assign, readonly) BOOL zAppIconUsesTitleColor;

@property (nonatomic, copy, readonly) NSString *iconName;
@property (nonatomic, copy, readonly) NSString *displayName;

@property (nonatomic, copy, readonly) NSString *tip;
@property (nonatomic, copy, readonly) NSString *webUrl;
@property (nonatomic, copy, readonly, nullable) NSString *airplaneUrl;
@property (nonatomic, assign, readonly) int32_t tabPriority;
@property (nonatomic, assign, readonly) BOOL isZapp;

@property (nonatomic, assign) NSInteger badgeType;
@property (nonatomic, assign) BOOL enable;

- (instancetype)initWithTabId:(NSString *)tabId
                         name:(NSString *)name
                  displayName:(NSString *)displayName
                          tip:(NSString *)tip
                     iconName:(NSString *)iconName
                        appId:(NSString *)appId
                       webUrl:(NSString *)webUrl
                  airplaneUrl:(nullable NSString *)airplaneUrl
                     priority:(int32_t)priority
                       enable:(BOOL)enable
                 lightIconUrl:(nullable NSString *)lightIconUrl
                  darkIconUrl:(nullable NSString *)darkIconUrl;

- (ZMDynamicTabDataChange)updateWithName:(NSString *)name
                             displayName:(NSString *)displayName
                                     tip:(NSString *)tip
                                iconName:(NSString *)iconName
                                   appId:(NSString *)appId
                                  webUrl:(NSString *)webUrl
                             airplaneUrl:(nullable NSString *)airplaneUrl
                                priority:(int32_t)priority
                                  enable:(BOOL)enable
                           lightIconUrl:(nullable NSString *)lightIconUrl
                            darkIconUrl:(nullable NSString *)darkIconUrl;

- (instancetype)initWithZAppName:(NSString *)name
                           tabId:(NSString *)tabId
                         greyUrl:(nullable NSString *)greyUrl
                        lightUrl:(nullable NSString *)lightUrl
                         darkUrl:(nullable NSString *)darkUrl
                placeholderImage:(nullable NSImage *)placeholderImage;

/// Returns the fields changed by this update. Icon source changes require manager side effects.
- (ZMDynamicTabDataChange)updateWithZAppName:(NSString *)name
                                     greyUrl:(nullable NSString *)greyUrl
                                    lightUrl:(nullable NSString *)lightUrl
                                     darkUrl:(nullable NSString *)darkUrl
                            placeholderImage:(nullable NSImage *)placeholderImage;

- (void)updateZAppIcon:(NSImage *)icon useTitleColor:(BOOL)useTitleColor;
- (void)updateSelectedIcon:(nullable NSImage *)icon;
- (BOOL)updateAppearanceIcon:(NSImage *)icon forDarkMode:(BOOL)darkMode;
- (BOOL)hasZAppAppearanceIcon;

@end

NS_ASSUME_NONNULL_END

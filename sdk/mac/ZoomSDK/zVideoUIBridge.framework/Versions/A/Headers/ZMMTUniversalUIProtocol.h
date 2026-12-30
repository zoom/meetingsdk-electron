//
//  ZMMTUniversalUIProtocol.h
//  VideoUIBridge
//
//  Created by Davies Zhao on 2026/1/27.
//

#import <Foundation/Foundation.h>

@class ZMConfSession;

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSUInteger, ZMMTModuleObjectType) {
    ZMMTModuleObjectTypeWebinarQA,
    ZMMTModuleObjectTypeChat,
};

/**
 * @poster ZMMTEventPoster
 */
@protocol ZMMTUniversalUIProtocol <NSObject>

@optional
- (void)onModuleAfterCreated:(NS_ZM_CONF_UNIVERSAL_UI::UuiModuleName)moduleName;
- (void)onModuleBeforeDestroyed:(NS_ZM_CONF_UNIVERSAL_UI::UuiModuleName)moduleName;

/// Post object lifecycle events synchronously with the owning session.
- (void)onModuleObjectAfterCreated:(ZMMTModuleObjectType)objectType session:(ZMConfSession*)session;
- (void)onModuleObjectBeforeDestroyed:(ZMMTModuleObjectType)objectType session:(ZMConfSession*)session;

@end

NS_ASSUME_NONNULL_END

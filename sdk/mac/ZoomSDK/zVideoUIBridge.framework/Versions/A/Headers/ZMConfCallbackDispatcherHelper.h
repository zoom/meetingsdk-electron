//
//  ZMConfCallbackDispatcherHelper.h
//  VideoUIBridge
//
//  Created by davies zhao on 2024/5/16.
//

#import <Foundation/Foundation.h>
#include <zm_conf_callback_dispatcher/zm_conf_callback_dispatcher_api.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMConfCallbackDispatcherHelper : NSObject
+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::IZmConfCallbackDispatcher *)getConfCallbackDispatcher;
+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::IMultiConfContainerSinkDispatcher *)getMultiConfContainerSinkDispatcher;
+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::IConfSinkDispatcher *)getConfSinkDispatcher:(const CmmConfInstType &)conf_inst_type andRoomId:(const CmmUInt16&)room_id;
+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::IMultiConfSinkDispatcher *)getMultiConfSinkDispatcher:(const CmmConfInstType &)conf_inst_type;

#pragma mark - V2 (multi-mainconf)
// Per design doc Rev 8 §13.5: MainConf dispatcher lookups must use the V2
// (ConfInstIdKey) variants with a real conf_inst_id. Sub-inst types
// (BO / GR / PBO) may continue to use V1 — conf_inst_id=0 is tolerated for them.

+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::IConfSinkDispatcher *)getConfSinkDispatcherV2:(const NS_ZM_CONF_CALLBACK_DISPATCHER::ConfInstIdKey&)key;
+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::IShareSinkDispatcher *)getShareSinkDispatcherV2:(const NS_ZM_CONF_CALLBACK_DISPATCHER::ConfInstIdKey&)key;
+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::IAsShareSinkDispatcher *)getAsShareSinkDispatcherV2:(const NS_ZM_CONF_CALLBACK_DISPATCHER::ConfInstIdKey&)key;
+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::IInterpretationSinkDispatcher *)getInterpretationSinkDispatcherV2:(const NS_ZM_CONF_CALLBACK_DISPATCHER::ConfInstIdKey&)key;
+ (nullable NS_ZM_CONF_CALLBACK_DISPATCHER::ISignInterpretationSinkDispatcher *)getSignInterpretationSinkDispatcherV2:(const NS_ZM_CONF_CALLBACK_DISPATCHER::ConfInstIdKey&)key;
@end

NS_ASSUME_NONNULL_END

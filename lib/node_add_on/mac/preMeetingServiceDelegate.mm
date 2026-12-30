#include <climits>

#import "preMeetingServiceDelegate.h"
#include "zoom_node_addon.h"
#include "auth_service_wrap_core.h"
extern  ZNativeSDKWrap _g_native_wrap;
@implementation authServiceDelegate

+(authServiceDelegate *)share
{
    static authServiceDelegate *delegate = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        delegate = [[authServiceDelegate alloc] init];
    });
    return delegate;
}

-(instancetype)init
{
    self = [super init];
    if (self) {
        _authResult = ZNAUTHRET_NONE;
        _loginStatus = ZNLOGIN_IDLE;
        return self;
    }
    return nil;
}

-(void)dealloc
{
    _authResult = ZNAUTHRET_NONE;
    _loginStatus = ZNLOGIN_IDLE;
    [super dealloc];
}
- (void)onZoomSDKAuthReturn:(ZoomSDKAuthError)returnValue
{
    nativeErrorTypeHelp native_help;
    ZNAuthResult result = native_help.ZoomSDKAuthErrorTpye(returnValue);
    self.authResult = result;
    _g_native_wrap.GetAuthServiceWrap().onAuthenticationReturn(result);
}

- (void)onZoomSDKLoginResult:(ZoomSDKLoginStatus)loginStatus failReason:(ZoomSDKLoginFailReason)reason
{
    nativeErrorTypeHelp native_login_help;
    ZNLOGINSTATUS result = native_login_help.ZoomSDKLoginStatusType(loginStatus);
    nativeErrorTypeHelp help;
    ZNLoginFailReason failReason = help.ZNLoginFailReasonMap(reason);
    _g_native_wrap.GetAuthServiceWrap().onLoginReturnWithReason(result,failReason);
}

-(void)onZoomSDKLogout
{
    _g_native_wrap.GetAuthServiceWrap().onLogout();
}

-(void)onZoomIdentityExpired
{
    _g_native_wrap.GetAuthServiceWrap().onZoomIdentityExpired();
}

-(ZNAuthResult)getAuthResult
{
    return self.authResult;
}

-(ZNLOGINSTATUS)getLoginStatus
{
    return self.loginStatus;
}

-(void)onZoomAuthIdentityExpired
{
    _g_native_wrap.GetAuthServiceWrap().onZoomAuthIdentityExpired();
}
@end

#pragma remind
@implementation ZoomSDKRemindDelegate
{
    NSMutableDictionary<NSNumber *, NSDictionary *> *_reminderHandlers;
    unsigned int _nextReminderHandlerId;
    unsigned int _latestReminderHandlerId;
}

+(ZoomSDKRemindDelegate *)share
{
    static ZoomSDKRemindDelegate *delegate = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        delegate = [[ZoomSDKRemindDelegate alloc] init];
    });
    return delegate;
}

-(instancetype)init
{
    self = [super init];
    if (self) {
        _reminderHandlers = [[NSMutableDictionary alloc] init];
        _nextReminderHandlerId = 0;
        _latestReminderHandlerId = 0;
        _enableReminderHandler = nil;
        return self;
    }
    return nil;
}

-(void)dealloc
{
    [_reminderHandlers release];
    _reminderHandlers = nil;
    if(_enableReminderHandler)
    {
        [_enableReminderHandler release];
        _enableReminderHandler = nil;
    }
    [super dealloc];
}
- (unsigned int)storeReminderHandler:(ZoomSDKReminderHandler *)handler type:(ZNMeetingReminderType)type
{
    for (NSNumber *key in [_reminderHandlers allKeys]) {
        if ([_reminderHandlers[key][@"type"] unsignedIntValue] == type) {
            [_reminderHandlers removeObjectForKey:key];
        }
    }
    _latestReminderHandlerId = 0;
    if (!handler || _nextReminderHandlerId == UINT_MAX) {
        return 0;
    }
    unsigned int handlerId = ++_nextReminderHandlerId;
    _reminderHandlers[@(handlerId)] = @{@"handler": handler, @"type": @(type)};
    _latestReminderHandlerId = handlerId;
    return handlerId;
}

- (ZoomSDKReminderHandler *)reminderHandlerForId:(unsigned int)handlerId consume:(BOOL)consume
{
    unsigned int targetId = handlerId ? handlerId : _latestReminderHandlerId;
    ZoomSDKReminderHandler *handler = _reminderHandlers[@(targetId)][@"handler"];
    // Keep the handler alive when consuming it and during synchronous callbacks.
    [[handler retain] autorelease];
    if (consume) {
        [_reminderHandlers removeObjectForKey:@(targetId)];
        if (_latestReminderHandlerId == targetId) {
            _latestReminderHandlerId = 0;
        }
    }
    return handler;
}

- (void)clearReminderHandlers
{
    [_reminderHandlers removeAllObjects];
    _latestReminderHandlerId = 0;
    // Keep the counter monotonic so IDs from a previous meeting stay invalid.
}

#pragma reminder delegate
-(void)onReminderNotify:(ZoomSDKReminderHandler*)handle reminderContent:(ZoomSDKReminderContent*)content
{
    ZNMeetingReminderContent remindContent{};
    if (content) {
        nativeErrorTypeHelp help;
        ZoomSDKReminderType sdkRemindType = content.type;
        remindContent.type = help.ZNReminderTypeMap(sdkRemindType);
        remindContent.handlerId = [self storeReminderHandler:handle type:remindContent.type];
        remindContent.title = (content.title ? [content.title UTF8String]: "");
        remindContent.content = (content.title ? [content.content UTF8String]: "");
        remindContent.is_blocking = content.isBlocking;
        remindContent.actionType = help.ZNActionTypeMap(content.actionType);
        if (remindContent.type == ZNTYPE_MULTI_DISCLAIMER ||
            remindContent.type == ZNTYPE_CONSOLIDATED_CUSTOM_DISCLAIMER) {
            for (NSNumber *type in content.multiReminderTypes) {
                ZoomSDKReminderType nativeType = (ZoomSDKReminderType)[type unsignedIntValue];
                remindContent.multiReminderTypes.push_back(help.ZNReminderTypeMap(nativeType));
            }
        }
    }
    _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().onReminderNotify(remindContent);
}

-(void)onEnableReminderNotify:(ZoomSDKMeetingEnableReminderHandler*)handle reminderContent:(ZoomSDKReminderContent*)content
{
    self.enableReminderHandler = handle;
    ZNMeetingReminderContent remindContent;
    if (content) {
        nativeErrorTypeHelp help;
        ZoomSDKReminderType sdkRemindType = content.type;
        remindContent.type = help.ZNReminderTypeMap(sdkRemindType);
        remindContent.title = (content.title ? [content.title UTF8String]: "");
        remindContent.content = (content.title ? [content.content UTF8String]: "");
        remindContent.is_blocking = content.isBlocking;
        remindContent.actionType = help.ZNActionTypeMap(content.actionType);
    }
    _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().onEnableReminderNotify(remindContent);
}

@end

#pragma direct share
@implementation directShareServiceDelegate

+(directShareServiceDelegate *)share
{
    static directShareServiceDelegate *delegate = nil;
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        delegate = [[directShareServiceDelegate alloc] init];
    });
    return delegate;
}

-(instancetype)init
{
    self = [super init];
    if (self) {
        _directStatus = DirectShareStatus_None;
        self.directShareHandler = nil;
        return self;
    }
    return nil;
}

-(void)dealloc
{
    _directStatus = DirectShareStatus_None;
    self.directShareHandler = nil;
}
#pragma direct share delegate
-(void)onDirectShareStatusReceived:(DirectShareStatus)status DirectShareReceived:(ZoomSDKDirectShareHandler *)handler
{
    nativeErrorTypeHelp help;
    ZNDirectShareStatus  ZNStatus = help.ZNSDKDirectShareStatus(status);
    self.directStatus = status;
    self.directShareHandler = handler;
    _g_native_wrap.GetAuthServiceWrap().GetDirectShareHelper().OnDirectShareStatusUpdate(ZNStatus);
}


-(DirectShareStatus)getDirectShare
{
    return self.directStatus;
}
@end


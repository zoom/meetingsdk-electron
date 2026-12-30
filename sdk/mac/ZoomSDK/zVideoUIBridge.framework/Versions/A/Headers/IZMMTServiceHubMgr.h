//
//  IZMMTServiceHubMgr.h
//  VideoUIBridge
//
//  Created by vinson.wang on 2025/5/15.
//  Copyright © 2025 zoom.us. All rights reserved.
//

#ifndef IZMMTServiceHubMgr_h
#define IZMMTServiceHubMgr_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#include <zServiceHubCore/zm_service_hub_interface.h>
#endif

NS_ASSUME_NONNULL_BEGIN

@protocol ZMRoutableObject;

/**
 * @router ZMMTShared
 */
@protocol IZMMTServiceHubMgr <ZMRoutableObject>
// Executes only allowlisted coachmark actions after validating their parameters.
- (BOOL)executeActionWithJSONContent:(NSString *)content;
#ifdef __cplusplus
- (BOOL)excuteAction:(const char *)serviceId actionInput:(zm_service_hub::ActionInput &)actionInput;
#endif
@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTServiceHubMgr_h */

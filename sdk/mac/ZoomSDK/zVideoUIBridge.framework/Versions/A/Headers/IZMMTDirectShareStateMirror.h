//
//  IZMMTDirectShareStateMirror.h
//  zVideoUI (Meeting subprocess)
//
//  Router-exposed read interface for the Meeting-side cache of the
//  PT process's Direct Share state. The cache itself is populated
//  asynchronously by `ZMMTDirectShareXProcReceiver` consuming
//  `meeting/direct-share/set-state` bus messages; this protocol is the sync
//  read endpoint used by ZMStatusBarMenuMgr. [ZOOM-1197031]
//
//  Copyright (c) Zoom Communications. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <Prism/ZMRoutableObject.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMMTDirectShareStateMirror <ZMRoutableObject>

/// Event_Status_{Show,Enable,On} bitmask, computed from the cached
/// (isAvailable, isPresenting, inMeetingOrConnecting) snapshot.
- (int)statusValue;

@end

NS_ASSUME_NONNULL_END

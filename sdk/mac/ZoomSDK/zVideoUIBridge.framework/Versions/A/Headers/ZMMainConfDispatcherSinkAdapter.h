//
//  ZMMainConfDispatcherSinkAdapter.h
//  VideoUIBridge
//
//  Created on 2026-05-27.
//  Copyright © 2026 zoom.us. All rights reserved.
//
//  Dispatcher-adapter-only forwarder for per-MainConf lifecycle callbacks.
//
//  Per design doc Rev 8 §13.5, MainConf sinks must be attached/detached at
//  the per-instance lifecycle hooks (OnMainConfCreated /
//  OnMainConfBeforeDestroyed) rather than at module-level messages
//  (AFTER_OBJ_CREATED / BEFORE_OBJ_DESTROYED). The framework explicitly
//  separates dispatcher-side creation from sink registration via
//  OnMainConfCreatedForDispatcher (dispatcher creates V2 dispatchers first)
//  and OnMainConfCreated (ZMMTSessionManager attaches after that).
//
//  This class is INFRASTRUCTURE only: it owns the C++ callback registration,
//  but no per-conf V2 state or lifecycle decisions. Meeting-level UI cleanup
//  flows through OnConfMgrBeforeLeave, while MainConf lifecycle is forwarded
//  to ZMMTSessionManager.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMMainConfDispatcherSinkAdapter : NSObject

/// Register C++ sink with IMainSessionManagerSinkDispatcher.
- (void)ensureRegistered;

/// Unregister C++ sink from IMainSessionManagerSinkDispatcher.
- (void)unregister;

@end

NS_ASSUME_NONNULL_END

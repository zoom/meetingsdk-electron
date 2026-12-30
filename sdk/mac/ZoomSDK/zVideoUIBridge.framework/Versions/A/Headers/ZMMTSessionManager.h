//
//  ZMMTSessionManager.h
//  VideoUIBridge
//
//  Created by Levi on 2026/01/06.
//  Copyright © 2026 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <stdint.h>
#import <zVideoUIBridge/ZMMTConstants.h>

@class ZMConfSession;
@class ZMMTSessionObject;

NS_ASSUME_NONNULL_BEGIN

typedef ZMMTSessionObject* _Nullable (^ZMMTMainConfSessionObjectFactoryBlock)(uint32_t confInstId);
typedef void (^ZMMTMainConfSessionObjectEnumerationBlock)(ZMMTSessionObject* sessionObject, uint32_t confInstId, BOOL* stop);

/// Manages architecture-level sink adapters for the meeting system.
/// Coordinates the lifecycle of the ConfMgr sink (ICmmConfMgrAPI events).
///
/// Per-MainConf lifecycle callbacks are received by a thin dispatcher adapter,
/// while this manager owns the corresponding session, V2 dispatcher-sink, and
/// current-identity lifecycle. Meeting-level termination is published directly
/// by the ConfMgr sink through ZMMTMeetingLifeProtocol.
@interface ZMMTSessionManager : NSObject

#pragma mark - Sink Lifecycle

/// Shared singleton instance
+ (instancetype)shared;

/// Setup architecture-level sinks. MainConf session objects are created from
/// real OnMainConfCreated confInstIds.
- (void)setupSinks;

/// Cleanup and unregister all sinks
- (void)cleanupSinks;

/// Session object factory supplied by VideoUI, where concrete CSBConfUI lives.
@property (nonatomic, copy, nullable) ZMMTMainConfSessionObjectFactoryBlock mainConfSessionObjectFactory;

#pragma mark - Live MainConf Query

/// The current MainConf instance id selected for the UI surface.
@property (nonatomic, assign, readonly) uint32_t currentMainConfInstId;

/// The current active MainConf session (the live meeting), specifically the MainConf —
/// NOT the sub-conf currently on screen (BO/GR/PBO/silent). Follows the current pointer,
/// so after OnCurrentMainConfChanged it points at the new inst immediately. CMD_CONF_READY
/// still gates UI business promotion; it no longer gates the default/current identity.
/// Every MainConf is stored and exposed as a concrete MainConf:<confInstId> session.
/// This is the single UI entry point for "which MainConf is live"; defaultSession is
/// only a legacy alias for this value and must not be used as callback/binding identity.
@property (nonatomic, strong, readonly, nullable) ZMConfSession* currentMainConfSession;

/// Whether the given session is the MainConf that currently owns the UI identity.
- (BOOL)isCurrentMainConfSession:(nullable ZMConfSession*)session;

/// Whether a MainConf switch is in progress and the meeting window should be preserved.
/// True from OnCurrentMainConfChanged until the handoff finishes. Use this for
/// in-flight handoff coordination, including suppressing stale old-inst UI churn.
@property (nonatomic, assign, readonly) BOOL hasPendingMainConfTransition;

/// Whether the MainConf handoff has actually *begun on screen* — i.e. the current pointer
/// is switching and the transition placeholder should cover content.
@property (nonatomic, assign, readonly) BOOL isMainConfTransitionActive;

#pragma mark - ConfMgr Event Routing

/// Routes a native ConfMgr status event to the current logical MainConf. The
/// status values are the integer representation of zm::ConfMgrStatus.
- (void)handleConfMgrStatusChangedFrom:(NSInteger)oldStatus
                                    to:(NSInteger)newStatus;

/// Routes the ConfMgr waiting-UI state to the current logical MainConf.
- (void)handleConfMgrShowWaitingUI:(BOOL)show;

#pragma mark - ConfInst Event Classification

/// Whether CMD_CONF_READY from this confInst may be promoted to onConfReady,
/// MeetingDidStart, and SessionDidStart. This does not block confInst/resource
/// readiness; a backup MainConf may be resource-ready before it is the live UI
/// meeting.
- (BOOL)shouldPromoteConfReadyForSession:(nullable ZMConfSession*)session;

/// Whether this raw conf status callback should be blocked from UI business.
/// Raw CMD callbacks may arrive before CMD_CONF_READY or during old MainConf cleanup.
- (BOOL)shouldSkipConfStatusUIBusinessForSession:(ZMConfSession*)session cmd:(uint32_t)cmd ret:(uint32_t)ret;

/// Whether this raw user status callback should be blocked from UI business.
/// User status UI business requires the session to be ready and current.
- (BOOL)shouldSkipUserStatusUIBusinessForSession:(ZMConfSession*)session cmd:(uint32_t)cmd;

/// Records CMD_CONF_READY resource readiness for MainConf business promotion.
- (void)recordConfReadyForSession:(nullable ZMConfSession*)session ret:(uint32_t)ret;

/// Consumes the one-shot MainConf ready business promotion token.
- (nullable NSNumber*)consumeConfReadyPromotionRetForSession:(nullable ZMConfSession*)session;

#pragma mark - MainConf Session Registry

/// Handles OnMainConfCreated after its V2 dispatcher has been created. Creates
/// the retained session object and attaches its confInst sink to that dispatcher.
- (void)handleMainConfCreatedForConfInstId:(uint32_t)confInstId;

/// Handles OnMainConfBeforeDestroyed. Detaches the V2 dispatcher sink before
/// releasing the retained session object.
- (void)handleMainConfBeforeDestroyedForConfInstId:(uint32_t)confInstId;

/// Returns an existing MainConf session object without creating one.
- (nullable ZMMTSessionObject*)mainConfSessionObjectForConfInstId:(uint32_t)confInstId;

/// Handles the Cmm current MainConf handoff. This immediately switches the
/// UI-facing current/default identity to the new MainConf and starts/keeps the
/// transition guard. CMD_CONF_READY is handled separately as business readiness.
- (BOOL)handleCurrentMainConfChangedFrom:(uint32_t)oldConfInstId to:(uint32_t)newConfInstId;

/// Finishes the pending MainConf transition only after the pending target has received
/// CMD_CONF_READY. Returns YES when the transition finished.
- (BOOL)finishMainConfTransitionIfReady;

#pragma mark - Retained MainConf Utilities

/// Enumerates retained MainConf session objects.
- (void)enumerateMainConfSessionObjectsUsingBlock:(ZMMTMainConfSessionObjectEnumerationBlock)block;

/// Retries UI sink registration for retained MainConf session objects.
- (void)registerUISinksIfNeededForMainConfSessions;

@end

NS_ASSUME_NONNULL_END

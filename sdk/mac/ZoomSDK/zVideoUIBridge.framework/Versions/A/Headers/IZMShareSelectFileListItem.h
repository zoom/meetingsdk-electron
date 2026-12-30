//
//  IZMShareSelectFileListItem.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>
#import "ZMShareSelectFileListItemType.h"
#import "ZMMTDocSharePickerRecentFileItem.h"

@class ZMConfSession;

NS_ASSUME_NONNULL_BEGIN

@protocol IZMShareSelectFileListItem <NSObject>

@required
@property (nonatomic, readonly, assign) ZMShareSelectFileListItemType type;
@property (nonatomic, readonly, copy)   NSString *displayName;
@property (nonatomic, readonly, copy)   NSString *ownerName;
@property (nonatomic, readonly, copy)   NSString *docId;

- (void)startShareInMeeting:(ZMConfSession *)session;

@optional
/// Defaults to YES; disabled rows render dimmed and are skipped by auto-select / arrow nav.
@property (nonatomic, readonly, assign) BOOL enabled;

/// Pre-formatted "last viewed" text (sources localize themselves).
@property (nonatomic, readonly, copy, nullable) NSString *lastViewedDisplayText;

/// Caller's *current* in-doc permission — preselected, NOT the ceiling.
/// Use canEditPermission / canCommentPermission for max-level.
@property (nonatomic, readonly, assign) ZMMTDocParticipantAccess participantPermission;

/// Drives the ZUI dropdown ceiling: YES → View+Comment+Edit.
@property (nonatomic, readonly, assign) BOOL canEditPermission;

/// Considered after canEditPermission (YES + Edit=NO → View+Comment).
@property (nonatomic, readonly, assign) BOOL canCommentPermission;

/// Pre-selects the dialog's "Allow persistent access ..." checkbox.
@property (nonatomic, readonly, assign) BOOL persistentSharePermission;

@end

NS_ASSUME_NONNULL_END

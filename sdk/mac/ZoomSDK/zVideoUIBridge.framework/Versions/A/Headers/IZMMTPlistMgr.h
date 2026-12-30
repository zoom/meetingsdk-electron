//
//  IZMMTPlistMgr.h
//  VideoUI
//
//  Created by Francis Zhuo on 10/18/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTRosterList;

/**
 * @router ZMMTShared
 */
@protocol IZMMTPlistMgr <ZMRoutableObject>
- (void)userRecordStatusChangedWithUser:(nullable ZMUser *)user;
- (void)onAllowPlistRenameStatusChanged;

- (void)userInterpretStatusChangedWithUser:(ZMUser *)theUser;

//roster changed
- (void)onUserRosterChanged:(ZMMTRosterList*)roster session:(ZMConfSession*)session;

- (void)userLivePrivilegeStatusChangedWithUser:(ZMUser *)theUser;//ZOOM-426827
- (void)userInvitedToPBOStatuesChangedWithUser:(ZMUser *)zmUser;//ZOOM-484917
- (void)onAttendeeRosterChanged;
- (void)onRSGWUserVolumeChanged:(ZMConfSession*)confSession;
- (void)onRSGWUserActiveChanged:(ZMConfSession*)confSession;

//smart tag
- (void)onSmartTagUserChanged:(ZMUser *)zmUser;

//Invite
- (BOOL)isSupportInvite;
- (BOOL)isSupportInviteAPI;
- (void)onShowInvite;
- (void)openParticipantPanel;
- (void)openPanelistPanel;
- (void)closeParticipantPanel;
- (BOOL)isPlistPanelShowing;

- (void)attendeeGuestStatusChangedWithUser:(ZMUser *)theUser;

// ToolSuite
- (void)setPopupParticipantWindowEnalbe:(BOOL)inbPopup;
- (void)showFloatPlistPanel;
- (void)closeFloatPlistPanel;
- (NSWindow *)window;
- (void)updatePlistUI;

- (void)userFeedbackChangedWithUser:(ZMUser *)theUser;

- (void)onBotRelationChangedForUser:(ZMUser *)zmUser;

- (void)showMuteAllStatusTip;
@optional
- (void)onGrantCohostWithUser:(ZMUser *)user;
- (void)putAllUsersToGreenRoom:(NSUInteger)action includeMyself:(BOOL)includeMyself;
- (void)onMakePanelistWithId:(ZMUserID)userId;

@end

NS_ASSUME_NONNULL_END

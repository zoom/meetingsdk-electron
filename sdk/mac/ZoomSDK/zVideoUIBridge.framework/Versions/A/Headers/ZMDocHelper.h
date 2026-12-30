//
//  ZMDocHelper.h
//  VideoUIBridge
//
//  Created by Molay.Yu on 2024/1/12.
//

#import <zVideoUIBridge/ZMBaseHelper.h>
#import <zVideoUIBridge/ZMMTDocSharePickerRecentFileItem.h>
#import <zVideoUIBridge/ZMDocImportTaskInfo.h>

@class ZMShareSource;
@class ZMMTDocSharePickerEmptyStateStrings;

NS_ASSUME_NONNULL_BEGIN

@interface ZMDocHelper : ZMBaseHelper

- (BOOL)isDocEnable;
- (BOOL)isPresentingDoc;
- (BOOL)isViewingDoc;
- (BOOL)isInDocMode;

- (NSArray<ZMShareSource *> *)getViewableDocShareSources;
- (NSString *)getDashboardURL;

/// docId of the first doc I am currently sharing in this meeting; nil when I
/// am not the presenter of any doc. Read-through to GetMyCollaborationSources.
- (nullable NSString *)getMyInProgressShareDocId;
- (BOOL)stopAllShareDocs;

#ifdef __cplusplus
- (zm::docs::DocsPermission)getDocPermission;
- (zm::docs::ShareError)notifyDocsShareDialogResult:(BOOL)result withJSCallID:(NSString *)jsCallID;
#endif

- (void)enableDocShareStreamForRecording:(BOOL)bRecordDocShare;

- (BOOL)isSidePanelPopUpEnabled;
- (void)setIsSidePanelPopUpEnabled:(BOOL)enabled;

- (BOOL)isZoomDocsAllowedDomain:(nullable NSString *)url;

//MARK: - MeetingNotes
- (BOOL)isMeetingNotesEnabled;
- (NSString*)getMeetingNotesUrl;

- (BOOL)isMeetingNotesPopout;
- (void)notifyMeetingNotesPopCapability:(BOOL)enabled;
- (void)notifyMeetingNotesPopStatus:(BOOL)isPopout;

#pragma mark - ZoomDocs Recent file list & Permission (Share Picker Refresh)

/// ObjC surface over zm::docs::ICmmDocsRecentFileList / ICmmDocsPermissionSetting.
/// Re-read on kRecentFileListUpdate / kPermissionSettingUpdate; do NOT cache snapshots.

- (BOOL)isRecentFileListReady;
/// Use to skip duplicate updateRecentFileListForce: calls.
- (BOOL)isRecentFileListInRequest;
/// C++ side de-duplicates, but callers should still short-circuit via isRecentFileListInRequest.
- (void)updateRecentFileListForce:(BOOL)force;
/// Sets the number of recent items returned by the common recent-file interface.
- (void)setRecentFileListMaxCount:(NSInteger)maxCount;
/// Recent list for the given hub filter; returns @[] when unavailable.
- (NSArray<ZMMTDocSharePickerRecentFileItem *> *)allRecentFileItemsWithFilter:(ZMMTDocHubFileFilter)filter;
/// Returns [ZMMTDocSharePickerEmptyStateStrings empty] when unavailable; never nil.
- (ZMMTDocSharePickerEmptyStateStrings *)recentFileListEmptyStateStrings;

#pragma mark - ZoomDocs hub file filter (Files Picker type filter)

/// Session-scoped hub filter shared by recent + search; defaults to AllTypes.
@property (nonatomic, assign) ZMMTDocHubFileFilter hubFileFilter;

#pragma mark - ZoomDocs Search file list (Files Picker V2)

/// ObjC surface over zm::docs::ICmmDocsSearchFileList; UI owns debounce.

/// Update/start the search; query is limited to 256 characters, empty query cancels it, and results reuse the recent-file item shape.
- (void)updateSearchQuery:(NSString *)query;
/// Sets the number of search items returned by the common search-file interface.
- (void)setSearchFilesMaxCount:(NSInteger)maxCount;
/// YES while a search request is in flight — drives the loading state.
- (BOOL)isSearchFileListInRequest;
/// YES once the current query's result is in place; NO while requesting or after failure.
- (BOOL)isCurrentSearchResultReady;
/// Returns @[] when unavailable / not ready / failed; never nil. Reuses the recent-file item shape.
- (NSArray<ZMMTDocSharePickerRecentFileItem *> *)searchFileItems;

#pragma mark - ZoomDocs file thumbnails (Share Picker)

/// Returns the SDK-managed local thumbnail path when it is already available.
- (nullable NSString *)getFileThumbnailLocalPathForDocId:(NSString *)docId;
/// Starts an async thumbnail request; completion is delivered through the Docs sink event.
- (BOOL)requestFileThumbnailForDocId:(NSString *)docId;

- (BOOL)isPermissionSettingReady;
/// Use to skip duplicate updatePermissionSettingForce: calls.
- (BOOL)isPermissionSettingInRequest;
- (void)updatePermissionSettingForce:(BOOL)force;
/// NO when unavailable / not ready / no create rights. Permission is per DocFileType.
- (BOOL)hasCreatePermissionForFileType:(ZMMTDocFileType)fileType
                               subType:(ZMMTDocSubFileType)subType;
/// NO when unavailable / not ready / no share rights. Permission is per DocFileType.
- (BOOL)hasSharePermissionForFileType:(ZMMTDocFileType)fileType
                              subType:(ZMMTDocSubFileType)subType;

/// Server-side admin flag gating the refreshed Files-tab section.
- (BOOL)isClientFilesPickerEnabled;

/// Files Picker V2 flag: merges whiteboard into the docs file list and enables search.
- (BOOL)isClientFilesPickerV2Enabled;

/// Client Hub in-meeting import gate; shows the Files-toolbar Import entry.
- (BOOL)isClientHubImportEnabled;

/// Starts a Client Hub import for a local file; operationId is populated when started.
- (ZMDocImportStartResult)startImportFileAtPath:(NSString *)path
                                    operationId:(NSString *_Nullable *_Nonnull)operationId;

/// NO when the docs API is unavailable or the operation is unknown.
- (BOOL)cancelImportWithOperationId:(NSString *)operationId;

/// nil when the docs API is unavailable.
- (nullable ZMDocImportTaskInfo *)importTaskInfoForOperationId:(NSString *)operationId;

#pragma mark - ZoomDocs Share entry-points (Share Picker Refresh)

/// Share an existing recent doc; NO when the docs API is unavailable or the backend rejects.
///   - access        : View / Comment / Edit (reuses ZMMTDocParticipantAccess)
///   - makePermanent : persists across meetings when YES
///   - presentMode   : only honoured for presentation docs
- (BOOL)startShareFromRecentDocId:(NSString *)docId
                          fileType:(ZMMTDocFileType)fileType
                           subType:(ZMMTDocSubFileType)subType
                            access:(ZMMTDocParticipantAccess)access
                     makePermanent:(BOOL)makePermanent
                       presentMode:(BOOL)presentMode;

/// Create + share; DefaultDoc+Database → data table, otherwise CreateAndStartDocsShare.
- (BOOL)createAndStartShareWithFileType:(ZMMTDocFileType)fileType
                                subType:(ZMMTDocSubFileType)subType;

@end

NS_ASSUME_NONNULL_END

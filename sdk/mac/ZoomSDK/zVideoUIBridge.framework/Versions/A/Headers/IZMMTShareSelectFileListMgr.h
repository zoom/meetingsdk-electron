//
//  IZMMTShareSelectFileListMgr.h
//  VideoUIBridge
//

#import <Cocoa/Cocoa.h>

@class ZMConfSession;
@class ZPShareSelectWindowModel;
@class ZMShareSelectWindowModelGroup;

NS_ASSUME_NONNULL_BEGIN

/// Events the file-list router reports back to the share-select controller.
@protocol IZMMTShareSelectFileListMgrDelegate <NSObject>

- (void)shareSelectFileListRequestHideSelections;
- (void)shareSelectFileListNeedsRelayout:(CGSize)contentSize;
- (void)shareSelectFileListPreviewDidUpdate;
/// File-list data or permissions changed; the host decides between a section rebuild and an in-place reload.
- (void)shareSelectFileListDataDidChange;
/// The file-list selection was dropped (file gone or unavailable); the host must clear its own selection and refresh the Share button.
- (void)shareSelectFileListSelectionDidClear;

@end

/// Files tab of the share picker. Implemented in ShareScreenUI and resolved via ZMMTSharedFor.
@protocol IZMMTShareSelectFileListMgr <NSObject>

@property (nonatomic, weak, nullable) id<IZMMTShareSelectFileListMgrDelegate> delegate;

// Lifecycle
- (void)setupWithConfSession:(ZMConfSession *)confSession hostWindow:(NSWindow *)hostWindow;
- (void)windowWillShow;
- (void)windowDidShow;
- (void)windowWillClose;
- (void)onWillDestroy;
- (void)onFileListSegmentSelected:(BOOL)isFilesSegment;

// Files tab
- (BOOL)shouldAttachFileList;
- (ZMShareSelectWindowModelGroup *)filesModelGroupWithTitle:(NSString *)title
                                                  cloudRows:(NSArray<ZPShareSelectWindowModel *> *)cloudRows
                                          segmentIdentifier:(NSNumber *)segmentIdentifier;
- (void)logFilesTabStateWithUseListLayout:(BOOL)useListLayout
                             canShareDocs:(BOOL)canShareDocs
                                webPortal:(BOOL)webPortal;

// List view
- (NSInteger)displayedItemCount;
- (BOOL)isSelectionAvailable;
- (void)reloadFromDataSource;
- (BOOL)tryHandleShareButtonForSelectedItems:(NSArray<ZPShareSelectWindowModel *> *)selectedItems;

// Data source
- (void)triggerInitialRefreshIfNeeded;

// Import drop zone
- (nullable NSView *)importDropOverlayContainer;
- (BOOL)canAcceptImportFileDrop;
- (BOOL)handleDroppedFileURLs:(NSArray<NSURL *> *)urls hostWindow:(NSWindow *)hostWindow;

@end

NS_ASSUME_NONNULL_END

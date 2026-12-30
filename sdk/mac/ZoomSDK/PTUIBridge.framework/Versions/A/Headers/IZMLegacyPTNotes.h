//
//  IZMLegacyPTNotes.h
//  PTUIBridge
//
//  Created by Lester Gong on 2026/11/02.
//

#ifndef IZMLegacyPTNotes_h
#define IZMLegacyPTNotes_h

NS_ASSUME_NONNULL_BEGIN

class IZoomNotesApp;

@protocol IZMLegacyNotesTabMgr <NSObject>

@optional
@property (nonatomic) BOOL visible;
@property (strong, readonly, nonnull) ZMTabItemMgr * asZMTabItemMgr;

@end


@protocol IZMLegacyPTNotes <ZMPTRoutableObject>

@optional

- (void)createLegacyNotesTabMgr;
- (void)destroyLegacyNotesTabMgr;

@property (nonatomic, assign, readonly) BOOL isLegacyNotesFeatureEnabled;
@property (nonatomic, assign, readonly, nullable) IZoomNotesApp* legacyNotesApi;
@property (nonatomic, readonly, nullable, strong) id<IZMLegacyNotesTabMgr> legacyNotesTabMgr;

- (BOOL)tryToOpenShareLink:(NSString*)shareLinkURL;

- (BOOL)tryToOpenNoteID:(NSString*)noteID;

- (void)tryToOpenQualtricsFeedback:(NSString*)activeTab
                            sender:(id)sender;

@end

NS_ASSUME_NONNULL_END

#ifndef ZMSharedLegacyPTNotes
#define ZMSharedLegacyPTNotes ZMPTSharedFor(IZMLegacyPTNotes)
#endif /* ZMSharedLegacyPTNotes */

#endif /* IZMLegacyPTNotes_h */


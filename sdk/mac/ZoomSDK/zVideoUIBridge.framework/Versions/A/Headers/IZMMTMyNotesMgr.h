//
//  IZMMTMyNotesMgr.h
//  VideoUIBridge
//
//  Created for My Notes Manager Protocol
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMMTMyNotesEntry<NSObject>
- (NSString*)triggerAction;
- (NSString*)buttonText4Off;
- (NSString*)buttonText4On;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTMyNotesMgr <ZMRoutableObject>
@property(assign) BOOL isMynotesEnable;

- (void)startWithPayload:(NSDictionary *)payload;
- (BOOL)setAutoStartMyNotesEnabled:(BOOL)enabled;

#pragma mark - MeetingNotes
@property (nonatomic, assign) BOOL enableShowMyNotesPanel;
- (void)openMyNotesPanel;
- (void)closeMyNotesPanel;
- (void)popupMyNotesPanel;
- (void)popinMyNotesPanel;

- (void)startMeetingNotesWithPayload:(NSDictionary *)payload;
- (void)stopMeetingNotes;
- (void)restartMeetingNotes;

- (void)bringWindowToFront:(BOOL)makeKey;

- (void)toggleMyNotesPanelFromTopbar;
@optional
- (void)enterSystemMinimize;
- (void)enterMinimalViewMode;
- (void)enterMinimalViewModeIfNeeded;
- (void)exitMinimalViewModeIfNeeded;

@required
#pragma mark - A/B Test
- (id<ZMMTMyNotesEntry>)mynotesEntry;
- (void)AddFirstTimeShowEntryEvent;
- (void)AddClickMynotesEntryEvent;
@end

NS_ASSUME_NONNULL_END


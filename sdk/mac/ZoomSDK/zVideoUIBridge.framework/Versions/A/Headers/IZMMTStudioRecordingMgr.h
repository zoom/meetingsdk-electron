//
//  IZMMTStudioRecordingMgr.h
//  VideoUIBridge
//
//  Created by Brace Liu on 2025-10-20.
//

#import <Foundation/Foundation.h>

@class ZMMTRosterList;
@class ZMConfSession;
@class ZMToolBarComponent;

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMMTStudioRecordingMgr <ZMRoutableObject>

@property (nonatomic, readonly) BOOL isStudioRecordingShowing;
@property (nonatomic, readonly) BOOL isStudioRecordingPopout;

- (BOOL)isStudioRecordingEnabled;
- (void)openStudioRecording;
- (void)closeStudioRecording;
- (void)setEnablePopup:(BOOL)enable; // Switch between side panel and popup window

- (void)onUserRosterChanged:(ZMMTRosterList *)roster session:(ZMConfSession*)session;
@end

NS_ASSUME_NONNULL_END


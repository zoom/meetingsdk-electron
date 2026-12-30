//
//  IZMMTMediaStreamMgr.h
//  VideoUI
//
//  Created by Javenlee.Li on 2024/6/5.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMMediaServerDataSourceDelegate;

/**
 * @router ZMMTShared
 */
@protocol IZMMTMediaStreamMgr <ZMRoutableObject>

@property (nonatomic, strong, readonly) NSArray *servers;
@property (nonatomic, strong, readonly) NSArray *serversForMediaStreamTopBar;
@property (nonatomic, weak, nullable) id<ZMMediaServerDataSourceDelegate> dateSouceDelegate;

- (BOOL)canShowEntrance;
- (BOOL)isCurrentSessionSupport;
- (NSString *)appId;

- (void)popupWindowEnalbed:(BOOL)enable;
- (BOOL)isPopupWindowEnabled;
- (BOOL)isPanelShowing;
- (void)openMediaStreamPanel;
- (void)closeMediaStreamPanel;
- (void)showFloatPanel;
- (void)closeFloatPanel;
- (void)showServerBubbleAtPoint:(NSPoint)point parentWindow:(NSWindow *)parentWindow tabID:(NSString *)tabID;
- (void)closeServerBubble;

//callback
- (void)onIndicatorTabReceived:(NSString *)tabId;
- (void)onIndicatorAppStatusUpdated:(NSString *)noticeId app:(const CmmIndicatorAppItem&)indicator_app;
- (void)onIndicatorTabDeleted:(NSString *)tabID;
- (void)onCommonNoticeDeleted:(const CmmNoticeSet&)cmm_notice;
- (void)onZoomStreamingServiceSwitchChanged:(BOOL)newSwitch;
- (void)onZssStatusChanged;
@end

NS_ASSUME_NONNULL_END

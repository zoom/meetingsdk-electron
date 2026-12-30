//
//  IZMAppSignalMgr.h
//  zVideoUIBridge
//
//  Created by Francis Zhuo on 6/1/23.
//  Copyright © 2023 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMBubbleObject;

/**
 * @router ZMMTShared
 */
@protocol IZMAppSignalMgr <ZMRoutableObject>
@property(nonatomic, retain) ZMBubbleObject* appListBubble;
- (void)onConfReady;
- (void)updateAppListBubbleAppearance;

- (NSInteger)appSignalTipDisplayTimes;
- (void)addAppSignalTipDisplayTimes;

#pragma mark - sink callback
- (void)onConfAppSignalStatusChange;
- (void)onConfAppListRequestCallBack:(BOOL)success;
- (void)onConfAppIconReady:(NSString*)appID;
- (void)onConfAppLearnMoreLinkCallBack:(NSString*)appID link:(NSString*)moreLink;

- (BOOL)requestGetAppList;

- (BOOL)isAppSignalReady;
- (NSString*)appDescriptionTitle;
- (NSString*)appDescriptionSummary;
@end

NS_ASSUME_NONNULL_END

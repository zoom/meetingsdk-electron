//
//  ZMMTMeetingInfoHelper.h
//  VideoUIBridge
//
//  Created by Karen Cao on 12/12/24.
//

#import <zVideoUIBridge/ZMBaseHelper.h>
#import <zVideoUIBridge/ZMSmartAgendaDocInfo.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMMTMeetingInfoHelper : ZMBaseHelper
- (BOOL)isPopupNewMeetingInfoWindowEnabled;
- (void)setPopupNewMeetingInfoWindowEnable:(BOOL)enabled;
- (BOOL)isMeetingDetailEnabled;
- (BOOL)isMeetingHasAssets;
- (BOOL)isSmartAgendaEnabled;
- (ZMSmartAgendaDocInfo *)getSmartAgendaDocInfo;

@end
NS_ASSUME_NONNULL_END

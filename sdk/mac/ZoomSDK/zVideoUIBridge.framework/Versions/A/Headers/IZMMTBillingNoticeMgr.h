//
//  IZMMTBillingNoticeMgr.h
//  VideoUI
//
//  Created by martin yu on 2024/11/26.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#ifndef IZMMTBillingNoticeMgr_h
#define IZMMTBillingNoticeMgr_h

NS_ASSUME_NONNULL_BEGIN

@protocol ZMMTBillingNotice <NSObject>
@property (nonatomic, copy, readonly) NSString *title;
@property (nonatomic, copy, readonly) NSString *desc;
@property (nonatomic, copy, readonly, nullable) NSString *primaryButtonTitle;
@property (nonatomic, copy, readonly, nullable) void (^primaryButtonClickedBlock)(void);
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTBillingNoticeMgr <ZMRoutableObject>
@property (nonatomic, assign, readonly) BOOL isCommonCoachmarkShowing;

- (void)hideAllZpnsCoachmarks;
- (BOOL)isZpnsCoachmarkShowingForEntry:(NSString *)entry NS_SWIFT_NAME(isZpnsCoachmarkShowing(forEntry:));
- (void)hideZpnsCoachmarksForEntry:(NSString *)entry NS_SWIFT_NAME(hideZpnsCoachmarks(forEntry:));
- (BOOL)requestToReportAICMarketInfoWithEventType:(NSString *)eventType;

// upsell
#ifdef __cplusplus
- (id<ZMMTBillingNotice> _Nullable)getUpSellToolBarNoticeWithType:(ZUUI::LargeMeetingUpsellPrompt)type;
- (void)onPlistBannerShow:(BOOL)show type:(ZUUI::OnlineBusinessBannerType)type;
- (void)showCmmZpnsToast:(const CmmZpnsToast&)toast;
#endif
- (ZMTagView *)getPlistBannerView;

// upgrade
- (ZMTagView * _Nullable)getUpgradeBanner:(ZMMTUpgradeEntrance)entrance;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTBillingNoticeMgr_h */

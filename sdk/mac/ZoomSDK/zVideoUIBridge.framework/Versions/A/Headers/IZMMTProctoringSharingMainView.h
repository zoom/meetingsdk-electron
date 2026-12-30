// Copyright © 2026 zoom.us. All rights reserved.

#import <zVideoUIBridge/ZPConfSharingMainView.h>
#import <zVideoUIBridge/ZMMTViewType.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMShareSource;
@protocol IZMMTProctoringSharingMainView;

@protocol ZMMTProctoringSharingMainViewDelegate <ZMConfSharingMainViewDelegate>
- (void)fullButtonClickedOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (void)exitButtonClickedOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (void)leftButtonClickedOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (void)rightButtonClickedOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (BOOL)canShowLeftButtonOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (BOOL)canShowRightButtonOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (nullable NSString *)desktopInfoOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (NSInteger)countOfPagesOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (NSInteger)selectedPageOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
- (nullable ZMShareSource *)zmShareSource;
@optional
- (void)updateUIOnSharingMainView:(ZPConfSharingMainView<IZMMTProctoringSharingMainView> *)mainView;
@end

@protocol IZMMTProctoringSharingMainView <NSObject>
@property (nonatomic, weak) id<ZMMTProctoringSharingMainViewDelegate> viewDelegate;
@property (nonatomic, assign) ZMMTType viewType;
- (void)updateUI;
@end

NS_ASSUME_NONNULL_END

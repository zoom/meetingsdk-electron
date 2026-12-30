//
//  ZMSTVirtualEffectsViewController.h
//  ZoomSetting
//
//  Created by Vinson Wang on 2024/3/26.
//


#import "IZMSTVirtualEffectsMgr.h"

NS_ASSUME_NONNULL_BEGIN

@interface ZMSTVirtualEffectsSearchable : NSObject
@property (nonatomic, copy) NSString* stringToMatch;
@property (nonatomic, copy) NSString* stringToDisplay;
@property (nonatomic, assign) int tabItemType;// ZMSTVirtualEffectsItemType
@property (nonatomic, assign) BOOL toBottom;
@property (nonatomic, copy, nullable) BOOL (^howToMatch)(ZMSTVirtualEffectsSearchable* targetSearchable, NSView* view);
@property (nonatomic, copy, nullable) void (^howToHighlight)(NSView* targetView, NSView* hightlightView);
@end

@interface ZMSTVirtualEffectsViewController : ZMBaseViewController

@property (nonatomic, assign) ZMSTVirtualEffectsScene scene;

- (void)reloadData;

- (void)updatePreview;

- (void)greenScreenStateChanged;

- (void)showWithAction:(NSString *)action;

- (void)showVB;

- (void)showFilters;

- (void)showAvatar;

- (void)showVirtualEffects;

- (BOOL)isHumanAvatarWindowShowing;

- (void)stopPreview;

- (void)closeHumanAvatarWindowIfNeed;

@end

#pragma mark - Search

@interface ZMSTVirtualEffectsViewController (Search)

- (void)onSearchSelect:(NSString*)searchableKey;

@property (nonatomic, copy, readonly) NSDictionary<NSString*, ZMSTVirtualEffectsSearchable*>* searchables;

- (void)collectSearchables;

@end

NS_ASSUME_NONNULL_END

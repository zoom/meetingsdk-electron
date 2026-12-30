//
//  ZMMainTabsAdapter.h
//  ChatUI
//
//  Created by Kay Fu on 2023/11/20.
//  Copyright © 2023 Zoom. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <PTUIBridge/IZMMainTabsDynamicHost.h>
#import <PTUIBridge/ZMNavigationBarConstants.h>
#import <PTUIBridge/ZMTabItem.h>

typedef NS_ENUM(NSUInteger, ZMMainTabsActionType) {
    ZMMainTabsActionToLeft,
    ZMMainTabsActionToRight,
    ZMMainTabsActionToFirst,
    ZMMainTabsActionToLast,
    ZMMainTabsActionToInsertLeft,
    ZMMainTabsActionToInsertRight
};

NS_ASSUME_NONNULL_BEGIN

@interface ZMMainTabsAdapter : NSObject

- (instancetype)initWithHost:(id<IZMMainTabsAdapterHost>)host;

- (BOOL)isTabOrderChanged;
- (nullable NSArray * )getDefaultList;

- (BOOL)hasCustomOrderTabs;

- (void)setCustomOrderTabs:(BOOL)flag;

- (void)onDragEnd:(ZMTabItem *)item;

- (void)moveItem:(ZMTabItem *)item toItem:(ZMTabItem *)toItem toPin:(BOOL)toPin actionType:(ZMMainTabsActionType)actionType;
- (void)moveItem:(ZMTabItem *)item toItem:(ZMTabItem *)toItem toPin:(BOOL)toPin actionType:(ZMMainTabsActionType)actionType slim:(BOOL)slim;




@end

NS_ASSUME_NONNULL_END

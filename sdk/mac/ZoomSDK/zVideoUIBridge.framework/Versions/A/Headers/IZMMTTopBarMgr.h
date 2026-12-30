//
//  IZMMTTopBarMgr.h
//  VideoUI
//
//  Created by Michael Lin on 2024/2/29.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#ifndef IZMMTTopBarMgr_h
#define IZMMTTopBarMgr_h

#import <Cocoa/Cocoa.h>
#import <zVideoUIBridge/ZMTopbarStatusPortocol.h>

@class ZMAutoFloatViewController, ZMTopbarBaseItem;
@class NSButton, NSColor, NSString, NSView;

NS_ASSUME_NONNULL_BEGIN

@protocol IZMMTTopBarMgr <ZMRoutableObject>

- (nullable ZMAutoFloatViewController *)createTopbarVCWithType:(ZMMTType)type style:(ZMTopbarStyle)style;
- (nullable ZMAutoFloatViewController *)topbarVCWithType:(ZMMTType)type style:(ZMTopbarStyle)style;
- (nullable ZMTopbarBaseItem *)workingItemForType:(ZMTopbarItemType)itemType inVCType:(ZMMTType)vcType;
- (void)setCurrentWorkingItemType:(ZMTopbarItemType)itemType workingInStyle:(ZMTopbarStyle)style vcType:(ZMMTType)vcType;
- (void)showPairAndViewsTopbarForType:(ZMMTType)type;
- (void)hidePairAndViewsTopbarForType:(ZMMTType)type;
/// Sorts registered and controller-local Info Topbar items in visual order.
- (NSArray<ZMTopbarBaseItem *> *)orderedInfoTopbarItems:(NSArray<ZMTopbarBaseItem *> *)items;
/// Registers one item instance and reuses it for the requested Info Topbar.
- (BOOL)registerInfoTopbarItem:(ZMTopbarBaseItem *_Nullable)item
          topbarViewControllerType:(ZMMTType)vcType;
/// Registers a batch of item instances and updates the existing Info Topbar once.
- (BOOL)registerInfoTopbarItems:(NSArray<ZMTopbarBaseItem *> *_Nullable)items
            topbarViewControllerType:(ZMMTType)vcType;
/// Removes registered item instances from existing Info Topbars by type.
- (void)unregisterInfoTopbarItemForType:(ZMTopbarItemType)itemType;
/// Removes a batch of registered item instances and updates each existing Info Topbar once.
- (void)unregisterInfoTopbarItemsForTypes:(NSArray<NSNumber *> *_Nullable)itemTypes;

/// VideoUI-owned UI services used by the shared topbar base item.
- (void)showMoreMenuForTopbarViewControllerType:(ZMMTType)type;

@end

/// BO broadcast tip behavior implemented by the extension-owned topbar item.
@protocol IZMTopbarBOBroadcastItem <NSObject>

- (void)showBroadcastTipAndDismissLater;

@end

@protocol IZMMTTopBarMgrEx <ZMRoutableObject>

@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTTopBarMgr_h */

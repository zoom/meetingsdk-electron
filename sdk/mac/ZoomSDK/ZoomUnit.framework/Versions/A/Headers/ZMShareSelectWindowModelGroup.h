//
//  ZMShareSelectWindowModelGroup.h
//  ZoomUnit
//
//  Created by Walt.Li on 2024/1/30.
//

#import <Cocoa/Cocoa.h>
#import <ZoomUnit/ZPShareSelectWindowModel.h>
#import <ZoomUnit/ZMShareSelectCustomView.h>

NS_ASSUME_NONNULL_BEGIN

/// A host-owned view mounted into the share picker collection view, either as a section
/// header or as the leading item of a section.
@interface ZMShareSelectCustomContent<__covariant ViewType : NSView *> : NSObject

@property (nonatomic, readonly, strong) ViewType view;
@property (nonatomic, readonly, assign) CGSize size;

+ (instancetype)contentWithView:(ViewType)view size:(CGSize)size;
- (void)updateSize:(CGSize)size;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// One collection view section. When customContent is set it occupies item 0 and
/// content[i] is displayed at item i + 1.
@interface ZMShareSelectWindowModelGroup : NSObject

@property (nonatomic, readonly, copy) NSString *title;
@property (nonatomic, readonly, copy) NSArray<ZPShareSelectWindowModel *> *content;
@property (nonatomic, assign) BOOL hasNewTag;
/// When > 0 and content exceeds it, only the first N items show, followed by a "View X more" item; 0 never collapses.
@property (nonatomic, assign) NSInteger collapseThreshold;
/// The owning top-level segment. Nil keeps the legacy factory semantics for callers
/// that do not use the segmented share picker layout.
@property (nullable, nonatomic, readonly, copy) NSNumber *segmentIdentifier;
/// Replaces the title label in the section header; title still drives the header's AX label.
@property (nullable, nonatomic, readonly, strong) ZMShareSelectCustomContent<NSView *> *customHeader;
@property (nullable, nonatomic, readonly, strong) ZMShareSelectCustomContent<ZMShareSelectCustomView *> *customContent;

+ (instancetype)modelGroupWithTitle:(NSString *)title
                            content:(NSArray<ZPShareSelectWindowModel *> *)content;

+ (instancetype)modelGroupWithTitle:(NSString *)title
                            content:(NSArray<ZPShareSelectWindowModel *> *)content
                   segmentIdentifier:(nullable NSNumber *)segmentIdentifier;

+ (instancetype)modelGroupWithTitle:(NSString *)title
                            content:(NSArray<ZPShareSelectWindowModel *> *)content
                  collapseThreshold:(NSInteger)collapseThreshold
                  segmentIdentifier:(nullable NSNumber *)segmentIdentifier;

+ (instancetype)modelGroupWithTitle:(NSString *)title
                       customHeader:(nullable ZMShareSelectCustomContent<NSView *> *)customHeader
                      customContent:(nullable ZMShareSelectCustomContent<ZMShareSelectCustomView *> *)customContent
                            content:(NSArray<ZPShareSelectWindowModel *> *)content
                  segmentIdentifier:(nullable NSNumber *)segmentIdentifier;

+ (instancetype)modelGroupWithTitle:(NSString *)title
                       customHeader:(nullable ZMShareSelectCustomContent<NSView *> *)customHeader
                      customContent:(nullable ZMShareSelectCustomContent<ZMShareSelectCustomView *> *)customContent
                            content:(NSArray<ZPShareSelectWindowModel *> *)content
                  collapseThreshold:(NSInteger)collapseThreshold
                  segmentIdentifier:(nullable NSNumber *)segmentIdentifier;

- (NSInteger)numberOfItems;
- (BOOL)isCustomContentItemAtIndex:(NSInteger)itemIndex;
- (BOOL)isViewMoreItemAtIndex:(NSInteger)itemIndex;
/// 0 when not collapsed.
- (NSInteger)hiddenCount;
- (BOOL)isCollapsed;
- (NSInteger)firstHiddenContentIndex;
/// Items excluding the "View X more" item.
- (NSInteger)displayedItemCount;
- (nullable ZPShareSelectWindowModel *)modelAtItemIndex:(NSInteger)itemIndex;
/// NSNotFound for content hidden behind "View X more".
- (NSInteger)itemIndexForContentIndex:(NSUInteger)contentIndex;
/// NSNotFound for the custom content item, the "View X more" item, or an out-of-range index.
- (NSUInteger)contentIndexForItemIndex:(NSInteger)itemIndex;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END

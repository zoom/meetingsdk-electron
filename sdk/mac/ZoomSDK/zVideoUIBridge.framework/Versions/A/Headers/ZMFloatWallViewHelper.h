//
//  ZMFloatWallViewHelper.h
//  VideoUIBridge
//
//  Created by martin.yu on 9/14/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMMTTheme.h>
#import <Prism/ZMMutableArray.h>
#import <zVideoUIBridge/ZMUIConstants.h>
#import <zVideoUIBridge/ZMUser.h>

@class ZMConfSession;
@class ZMUser;
NS_ASSUME_NONNULL_BEGIN
@interface ZMFloatWallViewHelper : NSObject
+ (NSInteger)maxCountPerPageWithBounds:(NSRect)bounds userCount:(NSUInteger)userCount videoviewRects:(NSArray*_Nullable*_Nullable)rects row:(NSInteger*_Nullable)row col:(NSInteger*_Nullable)col maxRows:(NSInteger)maxRows maxCols:(NSInteger) maxCols videoSize:(NSSize)defaultVideoSize;
+ (NSInteger)maxCountPerPageWithoutMarginBounds:(NSRect)bounds userCount:(NSUInteger)userCount videoviewRects:(NSArray*_Nullable*_Nullable)rects row:(NSInteger*_Nullable)row col:(NSInteger*_Nullable)col;
@end

@interface ZMMTVideoLayout : NSObject
@property NSUInteger count;
@property(strong) NSArray<NSValue*>* rects;
@property(strong) NSArray<NSNumber*>* cornerMask;
@property NSUInteger rows;
@property NSUInteger cols;
@end

@interface ZMMTVideoLayoutParam : NSObject
@property NSRect bounds;
@property CGFloat videoMargin;
@property NSEdgeInsets edgeInsets;
@property NSSize videoSize;
@property NSInteger maxRows;
@property NSInteger maxCols;
@property ZMMTVideoCornerType cornerType;
@property BOOL isLayoutRTL;
@end

@interface ZMMTVideoLayoutHelper : NSObject
+ (ZMMTVideoLayout*)layoutForUserCount:(NSUInteger)userCount withParam:(ZMMTVideoLayoutParam*)parametric;
+ (NSUInteger)maxDisplayCountWithParam:(ZMMTVideoLayoutParam*)parametric;
@end

@interface ZMMTVideoUserParam : NSObject
@property(nonatomic,strong) ZMConfSession* confSession;
@property(nonatomic,strong) NSArray<ZMUser*>* inAllUserArray;
@property(nonatomic,strong) NSArray<ZMUser*>* oldUserArray;
@property(nonatomic,strong) ZMUser* inActiveUser;
@property(assign) ZMMTVideoSortType sortType;
@property(assign) BOOL isVideoOrderMode;
@property(assign) BOOL keepActiveLayout;
@property(assign) NSInteger countOfPerPage;
@property(assign) BOOL inFirstPage;
// Optional extra users to pin at the front of the fixed-slot region, after the
// base fixed users (producer / raise-hand / pinned / spotlight). Callers supply
// this list; the helper inserts them without any feature-specific knowledge.
@property(nonatomic, strong, nullable) NSArray<ZMUser*>* additionalFixedUsers;

@property(nonatomic,null_resettable,strong) ZMFastOrderedSet<ZMUser*>* outAllUserArray;
@property(nonatomic,strong) ZMFastOrderedSet<ZMUser*>* outFixedUserArray;
@property(nonatomic,strong) ZMUser* outMovedUser;
@end

@interface ZMMTVideoUserArrayHelper : NSObject
+ (BOOL)generateVideoUserArrayWithParam:(ZMMTVideoUserParam *)parametric;
+ (void)setupVideoUserArrayInDefaultModeWithParam:(ZMMTVideoUserParam *)parametric;
+ (void)setupVideoUserArrayInVideoOrderModeWithParam:(ZMMTVideoUserParam *)parametric;
@end
NS_ASSUME_NONNULL_END

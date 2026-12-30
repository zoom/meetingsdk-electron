//
//  ZMAssignedGroupSearchResult.h
//  ZoomUnit
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMZBuddyGroup;

@interface ZMAssignedGroupSearchResult : NSObject

@property (nonatomic, retain, nullable) ZMZBuddyGroup *group;
@property (nonatomic, retain, nullable) NSArray *jids;

@end

NS_ASSUME_NONNULL_END

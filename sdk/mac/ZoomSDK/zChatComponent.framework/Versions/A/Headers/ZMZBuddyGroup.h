//
//  ZMZBuddyGroup.h
//  zChatComponent
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMZBuddyGroup : NSObject

@property (nonatomic, copy, nullable) NSString *groupID;
@property (nonatomic, copy, nullable) NSString *groupName;
@property (nonatomic, assign) NSInteger groupType;

@end

NS_ASSUME_NONNULL_END

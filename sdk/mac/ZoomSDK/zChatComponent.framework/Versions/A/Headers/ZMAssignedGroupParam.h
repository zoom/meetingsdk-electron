//
//  ZMAssignedGroupParam.h
//  zChatComponent
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMAssignedGroupParam : NSObject

@property (nonatomic, copy, nullable) NSString *groupID;
@property (nonatomic, copy, nullable) NSString *localVersion;
@property (nonatomic, copy, nullable) NSString *targetVersion;
@property (nonatomic, assign) NSInteger cursor;
@property (nonatomic, assign) NSInteger limit;

@end

NS_ASSUME_NONNULL_END

//
//  ZMAssignedGroupResult.h
//  zChatComponent
//
//  Created by zhengrong xiao on 2021/11/19.
//

#import <Foundation/Foundation.h>
@class ZMAssignedGroupParam;

NS_ASSUME_NONNULL_BEGIN

@interface ZMAssignedGroupResult : NSObject

@property (nonatomic,retain,nullable) ZMAssignedGroupParam *groupParam;
@property (nonatomic,retain,nullable) NSArray<NSString *> *items;
@property (nonatomic,assign) NSInteger result; //0 is success
@property (nonatomic,assign) BOOL hasNextPage;
@property (nonatomic,copy,nullable) NSString *reqID;

@end



NS_ASSUME_NONNULL_END

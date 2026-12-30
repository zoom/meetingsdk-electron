#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMSipEntityCallerIDProtocol <NSObject>
@property (nonatomic, copy, readonly, nullable) NSString *extensionNumber;
- (nullable NSString *)firstNumber;
@end

@protocol ZMSipRingtoneCallerIDSettingsProtocol <NSObject>
@property (nonatomic, strong, readonly) NSMutableArray *userCallerIDs;
@property (nonatomic, strong, readonly) NSMutableArray *slgCallerIDs;
@property (nonatomic, strong, readonly) NSMutableArray *cqCallerIDs;
@property (nonatomic, strong, readonly) NSMutableArray *slaCallerIDs;
@end

NS_ASSUME_NONNULL_END

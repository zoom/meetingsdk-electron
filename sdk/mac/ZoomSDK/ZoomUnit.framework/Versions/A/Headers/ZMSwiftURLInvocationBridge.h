#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef id _Nullable (^ZMSwiftURLInvocationHandler)(NSDictionary<NSString *, id> *payload);

@interface ZMSwiftURLInvocationBridge : NSObject

/// Registers all actions for one feature before its first invocation.
+ (BOOL)registerFeaturePath:(NSString *)featurePath
                 moduleName:(NSString *)moduleName
                    actions:(NSDictionary<NSString *, ZMSwiftURLInvocationHandler> *)actions
                      error:(NSError * _Nullable * _Nullable)error;

@end

NS_ASSUME_NONNULL_END

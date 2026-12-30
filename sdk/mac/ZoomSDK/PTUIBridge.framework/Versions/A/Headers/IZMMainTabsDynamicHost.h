#import <Foundation/Foundation.h>

@protocol IZMMainTabsMgr;

@protocol IZMMainTabsAdapterHost <NSObject>
- (nullable id<IZMMainTabsMgr>)mainTabsManager;
@end

@protocol IZMMainTabsDynamicHost <NSObject>

- (void)notifyDynamicTabTokens:(NSDictionary *)tokens;

@end

//
//  ZMMTDocShareDashboardOptions.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMMTDocSharePickerRecentFileItem.h>

NS_ASSUME_NONNULL_BEGIN

/// Share-dialog deep-link options; AllTypes omits the dashboard `fileType` param.
@interface ZMMTDocShareDashboardOptions : NSObject
@property (nonatomic, assign) BOOL fromShare;
@property (nonatomic, copy, nullable) NSString *query;
@property (nonatomic, assign) BOOL showTemplates;
@property (nonatomic, assign) ZMMTDocHubFileFilter fileType;
@end

NS_ASSUME_NONNULL_END

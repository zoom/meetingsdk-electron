//
//  ZMReportWindowAdapter.h
//  ChatUI
//
//  Created by Cooper.Chen on 2024/5/14.
//  Copyright © 2024 Zoom. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <ZoomUnit/ZMScreenshotCallback.h>

@class PZMToastCoordinator;
@class NSView;

FOUNDATION_EXPORT NSString * const ZMReportProblemRouteFeaturePath;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionShowWindow;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionCloseWindow;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionShowPhone;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionShowMeeting;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionShowJMF;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionReportWhiteboard;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionReportNotes;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionReportDocs;
FOUNDATION_EXPORT NSString * const ZMReportProblemActionShowConfigured;

NS_ASSUME_NONNULL_BEGIN

@protocol ZMReportWindowHandleDelegate <NSObject>

@optional

- (nullable NSView *)createMyReportsViewWithBackHandler:(void (^)(void))backHandler
                                    attachmentPicker:(void (^)(void (^)(NSArray<NSString *> *)))attachmentPicker
    NS_SWIFT_NAME(createMyReportsView(backHandler:attachmentPicker:));
- (void)closeMyReports;

/// Gate for the My Reports entry, backed by the `enable_report_list` feature toggle.
/// Optional: when not implemented, My Reports stays hidden.
- (BOOL)isMyReportsEnabled NS_SWIFT_NAME(isMyReportsEnabled());

- (BOOL)submitJMFReport;

- (NSDictionary <NSString *, NSArray <NSString *> *> *)queryFeedbackIssues;

- (BOOL)submitReport:(NSString *)description
            ticketId:(NSString *)ticketId
          includeLog:(BOOL)includeLog
    userExperinceBug:(BOOL)userExperinceBug
           moduleInt:(NSInteger)moduleInt
           issueType:(NSInteger)issueType
         audioLogDir:(NSString *)audioLogDir
                date:(NSDate *)date
    attachmentsPaths:(NSArray <NSString *>*)attachmentsPaths;

- (void)showErrorToast:(NSString *)errorInfo;

- (NSWindow *)responsibleWindow;

@end

@interface ZMReportWindowAdapter : NSObject

//+ (BOOL)reportDogfoodIssue;
@property (nonatomic, weak) id<ZMReportWindowHandleDelegate> delegate;

@property (nonatomic, copy) NSString *privacyLink;

+ (instancetype)sharedInstance;

/// Dispatches a Report Problem UI request to the process that owns the UI.
/// The payload must contain only bounded string and number values.
+ (void)invokeReportWindowAction:(NSString *)action
                          payload:(nullable NSDictionary<NSString *, id> *)payload;

+ (NSDictionary <NSString *, NSArray <NSString *> *> *)queryFeedbackIssues;

+ (BOOL)submitJMFReport;

+ (BOOL)reportWithMemlogEnabled;

+ (NSInteger)featureMeetingTag;

+ (NSInteger)currentFeatureTab;

+ (BOOL)disableReportProblemGPO;

+ (BOOL)inCall;

+ (NSString *)zmIntToString:(NSInteger)num;

+ (void)captureScreenshotButtonClick:(id <ZMScreenshotCallback>)callback;

+ (nullable PZMToastCoordinator *)mainToastCoordinator;

@end

NS_ASSUME_NONNULL_END


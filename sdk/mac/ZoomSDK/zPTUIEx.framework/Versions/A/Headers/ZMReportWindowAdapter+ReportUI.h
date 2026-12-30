//
//  ZMReportWindowAdapter+ReportUI.h
//  zPTUIEx
//

#import <ZoomUnit/ZMReportWindowAdapter.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMReportWindowAdapter (ReportUI)

+ (NSString *)featureIDToLocalizedString:(NSString *)num;

+ (NSString *)issueTypeToLocalizedString:(NSString *)num isPhone:(BOOL)phone;

+ (BOOL)isPhoneFeatureType:(long)selectTag;

+ (NSInteger)featurePhoneTag;

+ (NSInteger)featureJoinMeetingFailureTag;

+ (NSInteger)featureDocTag;

+ (NSInteger)feedbackDocsOutMeeting;

+ (NSInteger)feedbackDocsInMeeting;

+ (NSInteger)featureNotesTag;

+ (NSInteger)featureWhiteTag;

+ (NSInteger)isWBOutOrInMeeting:(BOOL)isFromOutMeeting;

+ (NSInteger)isNotesOutOrInMeeting:(BOOL)isFromOutMeeting;

+ (NSInteger)featureClipsTag;

+ (NSInteger)feedbackClipsRecorder;

+ (NSInteger)feedbackClipsZoomClient;

+ (NSInteger)feedbackClipsWebBrowser;

+ (BOOL)isShowReportProblemUXCheckbox;

+ (BOOL)isDisableAttachmentForReportProblem;

+ (BOOL)isInMeeting;

+ (BOOL)submitReport:(NSString *)description
            ticketId:(NSString *)ticketId
          includeLog:(BOOL)includeLog
    userExperinceBug:(BOOL)userExperinceBug
           moduleInt:(NSInteger)moduleInt
           issueType:(NSInteger)issueType
         audioLogDir:(NSString *)audioLogDir
                date:(NSDate *)date
    attachmentsPaths:(NSArray<NSString *> *)attachmentsPaths;

@end

NS_ASSUME_NONNULL_END

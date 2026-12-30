//
//  IZMSecurityReportMgr.h
//  VideoUIBridge
//

#ifndef IZMSecurityReportMgr_h
#define IZMSecurityReportMgr_h

NS_ASSUME_NONNULL_BEGIN

@class ZMUser;

/**
 * @router ZMMTShared
 */
@protocol IZMSecurityReportMgr <ZMRoutableObject>

- (void)showReport;
- (void)showPreMeetingReport;
- (void)closeReportIfNeed;
- (void)closePreMeetingReport;
- (void)reportUser:(ZMUser *)user;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMSecurityReportMgr_h */

//
//  IZMPTReleaseNotesWindowMgr.h
//  PTUIBridge
//
//  Created by Lester Gong on 2026/11/09.
//

#ifndef IZMPTReleaseNotesWindowMgr_h
#define IZMPTReleaseNotesWindowMgr_h

NS_ASSUME_NONNULL_BEGIN


@protocol IZMPTReleaseNotesWindowMgr <NSObject>

@optional
- (void)showWindow:(ZMReleaseNotesEventSource)eventSource
   releaseNotesUrl:(NSString*)releaseNotesUrl
     versionString:(NSString*)versionString;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMPTReleaseNotesWindowMgr_h */


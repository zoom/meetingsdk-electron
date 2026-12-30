//
//  IZMMTDisclaimerMgr.h
//  VideoUIBridge
//
//  Created by Zoom on 10/21/26.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMConfSession;

/**
 * @router ZMMTShared
 */
@protocol IZMMTDisclaimerMgr <ZMRoutableObject>
- (void)showMeetingTranscriptDisclaimerIfNeeded:(ZMConfSession *)session;
@end

NS_ASSUME_NONNULL_END

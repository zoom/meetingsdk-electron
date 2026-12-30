//
//  IZMIncomingStreamMgr.h
//  VideoUIBridge
//
//  Created by Carol.Li on 2024/5/16.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMIncomingStreamMgr <ZMRoutableObject>

- (void)openIncomingStream;
- (void)closeIncomingStream;

- (BOOL)isIncomingStreamShowing;
- (BOOL)shouldShowIncomingStreamMenuForSession:(ZMConfSession *)confSession;

- (void)onRSGWStatusChanged:(NSInteger)status confSession:(ZMConfSession*)confSession;//status is rtmp_stream_status
@end

NS_ASSUME_NONNULL_END

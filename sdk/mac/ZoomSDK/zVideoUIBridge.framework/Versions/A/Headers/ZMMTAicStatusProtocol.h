//
//  ZMMTAicStatusProtocol.h
//  VideoUIBridge
//
//  Created by Francis Zhuo on 2026/1/24.
//  Copyright © 2026 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @poster ZMMTEventPoster
 */
@protocol ZMMTAicStatusProtocol <NSObject>
@optional
- (void)onMyNotesPageRefreshed;
- (void)onMyNotesPageHidden;

- (void)onAiCompanionPageRefreshed;
- (void)onAiCompanionPageHidden;

- (void)onTranscriptPageRefreshed;
@end

NS_ASSUME_NONNULL_END

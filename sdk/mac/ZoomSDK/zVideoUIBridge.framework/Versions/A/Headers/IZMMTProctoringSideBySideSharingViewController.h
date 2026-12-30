// Copyright © 2026 zoom.us. All rights reserved.

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMShareSource;

@protocol IZMMTProctoringSideBySideSharingViewController <NSObject>
- (void)startSharingViewWithShareSource:(ZMShareSource *)shareSource;
- (void)stopSharingView;
- (void)userSendingShareStatusDidChanged;
- (void)remoteSupportScreensParamUpdated;
@end

NS_ASSUME_NONNULL_END

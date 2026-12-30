//
//  ZMMTAudioProfileStatusProtocol.h
//  VideoUIBridge
//
//  Created by Javenlee Li on 2023/2/16.
//  Copyright © 2023 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMMTAudioProfileStatusProtocol <NSObject>

@optional
- (void)livePerformanceSupportUserChange;

@end

NS_ASSUME_NONNULL_END

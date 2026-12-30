//
//  ZMBOBroadcastVioceButton.h
//  VideoUI
//
//  Created by Howie Xu on 2022/7/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <zVideoUIBridge/IZMMTBreakoutSessionMgr.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMBOBroadcastVioceButton : ZMBaseView

@property (nonatomic, strong) ZMButton *voiceActionButton;

- (void)showUIWithBroadcastVoiceStatus:(ZMBOBroadcastVoiceStatus)broadcastVoiceStatus;

- (void)startTimer;

- (void)stopTimer;

@end

NS_ASSUME_NONNULL_END

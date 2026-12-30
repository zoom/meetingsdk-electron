//
//  zVideoUIBridge/IZMExtendMeetingMgr.h
//  VideoUIBridge
//
//  Created by davies zhao on 2023/6/19.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
@class ZMExtendMeetingBasicPlusCredits;

@protocol IZMExtendMeetingMgr <ZMRoutableObject>
@optional
- (ZMExtendMeetingBasicPlusCredits *)getUserBasicPlusCredits;
- (BOOL)canShowExtendMeeting;
- (void)startExtendMeetingTimer;
- (void)endExtendMeetingTimer;
- (BOOL)shouldHiddenExtendMeetingItem;
@end

@protocol IZMExtendMeetingUpdateProtocol <NSObject>
- (void)updateExtendMeetingItemWithRemainTime:(NSInteger)remainTime andElapsedTime:(NSInteger)elapsedTime;
@end

@protocol IZMExtendMeetingItemView <NSObject>
@property (nonatomic, assign) NSInteger tag;
@property (nonatomic, copy, nullable) void (^contentChanged)(void);
@end
NS_ASSUME_NONNULL_END

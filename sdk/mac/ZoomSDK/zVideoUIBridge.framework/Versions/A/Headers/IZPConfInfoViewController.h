//
//  IZPConfInfoViewController.h
//  VideoUIBridge
//
//  Created by Jun Pang on 10/21/26.
//

#ifndef IZPConfInfoViewController_h
#define IZPConfInfoViewController_h


NS_ASSUME_NONNULL_BEGIN

@protocol IZPConfInfoViewController <NSObject>

@property (nonatomic, readwrite, retain)NSString    *infoString;

- (void)showConnecting;
- (void)showInviteRoomDevice:(NSString *)roomName;
- (void)closeInviteRoomDevice;
- (void)joiningFlowStatusChanged;

@end

NS_ASSUME_NONNULL_END

#endif // !IZPConfInfoViewController_h

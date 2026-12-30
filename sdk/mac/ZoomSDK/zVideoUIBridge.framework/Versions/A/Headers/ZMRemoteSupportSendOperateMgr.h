//
//  ZMRemoteSupportSendMgr.h
//  SaasBeeConfUIModule
//
//  Created by walt.li on 9/23/21.
//  Copyright © 2021 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
@class ZMShareSource;
@interface ZMRemoteSupportSendOperateMgr : NSObject

@property (nonatomic, nullable, weak)ZMShareSource  *shareSource;

- (void)attendeeGotRemoteControlPrivilege;
- (void)attendeeLostRemoteControlPrivilege;
/////[ZOOM-47315]
- (BOOL)isSelectScreenWindowShowing;
- (void)showSelectScreenWindow;
- (void)hideSelectScreenWindow;
- (void)updateSelectScreenWindow;
@end

NS_ASSUME_NONNULL_END

//
//  IZMAvatarMgr.h
//  VideoUI
//
//  Created by Francis Zhuo on 2024/4/19.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMAvatarMgr <NSObject>
#pragma mark - edit avatar
- (BOOL)enableUploadAvatar;
- (void)addOrEditAvatar;
@end

NS_ASSUME_NONNULL_END

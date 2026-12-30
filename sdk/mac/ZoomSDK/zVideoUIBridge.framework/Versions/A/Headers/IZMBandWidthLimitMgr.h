//
//  IZMBandWidthLimitMgr.h
//  VideoUI
//
//  Created by Francis Zhuo on 10/18/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMBandWidthLimitMgr <NSObject>
- (void)onBandWidthLimitChanged;
@end

NS_ASSUME_NONNULL_END

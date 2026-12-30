//
//  IZMAICPlusMgr.h
//  VideoUIBridge
//
//  Created by Howie Xu on 1/11/24.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMAICPlusMgr <ZMRoutableObject>
- (void)showAICPlusDisclaimer;
- (void)closeAICPlusDisclaimer;
@end

NS_ASSUME_NONNULL_END

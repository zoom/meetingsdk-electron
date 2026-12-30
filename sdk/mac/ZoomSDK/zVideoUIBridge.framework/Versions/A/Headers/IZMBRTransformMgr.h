//
//  IZMBRTransformMgr.h
//  VideoUIBridge
//
//  Copyright © 2022 zoom.us. All rights reserved.
//

#ifndef IZMBRTransformMgr_h
#define IZMBRTransformMgr_h

#import <Foundation/Foundation.h>
#import <zVideoUIBridge/ZMMTViewType.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMTVideoViewController;

/**
 * @router ZMMTShared
 */
@protocol IZMBRTransformMgr <ZMRoutableObject>
- (nullable ZMMTVideoViewController *)newViewControllerWithType:(ZMMTType)type;
@end

NS_ASSUME_NONNULL_END

#endif /* IZMBRTransformMgr_h */

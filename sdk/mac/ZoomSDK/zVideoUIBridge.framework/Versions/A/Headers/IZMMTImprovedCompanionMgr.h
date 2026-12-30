//
//  IZMMTImprovedCompanionMgr.h
//  VideoUIBridge
//
//  Created by Molay.Yu on 2024/2/4.
//

@class ZMMTBaseViewController;

@protocol IZMMTImprovedCompanionViewController <NSObject>

@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTImprovedCompanionMgr <ZMRoutableObject>

- (ZMMTBaseViewController<IZMMTImprovedCompanionViewController> *)newViewControllerWithType:(ZMMTType)type;

@end

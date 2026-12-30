//
//  IZMPTMgr.h
//  PTUI
//
//  Created by fistice on 2024/10/12.
//

#ifndef IZMPTMgr_h
#define IZMPTMgr_h
#import <PTUIBridge/IZMClipsTab.h>

NS_ASSUME_NONNULL_BEGIN

@protocol IZMPTMgr <NSObject>

- (void)initModule;
- (nullable id<IZMClipsTab>)getClipsTabItem;

@end
#endif /* IZMPTMgr_h */

NS_ASSUME_NONNULL_END

//
//  ZMMTSharingVideoCellView.h
//  VideoUI
//
//  Created by Francis Zhuo on 6/29/23.
//  Copyright © 2023 zoom.us. All rights reserved.
//


#import <zVideoUIBridge/ZMMTBaseVideoCellView.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMMTSharingVideoCellView : ZMMTBaseVideoCellView
- (void)startShowingVideo:(ZMUser *)theUser;
- (void)stopShowingVideo;
@end

NS_ASSUME_NONNULL_END

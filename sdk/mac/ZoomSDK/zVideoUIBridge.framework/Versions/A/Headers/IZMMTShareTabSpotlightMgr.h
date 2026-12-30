//
//  IZMMTShareTabSpotlightMgr.h
//  VideoUIBridge
//
//  Created by Yutong.Xiu on 2024/11/14.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#ifndef IZMMTShareTabSpotlightMgr_h
#define IZMMTShareTabSpotlightMgr_h

@class ZMShareSource;

/**
 * @router ZMMTShared
 */
@protocol IZMMTShareTabSpotlightMgr <ZMRoutableObject>

// event
- (void)onShareSpotlightChangedToShareSource:(ZMShareSource *)shareSource;

// Workaround: common might return a wrong share id when receiving the share, therefore we need to update those ids sooner or later
- (void)updateWhiteboardShareId;

// accessibility
- (void)speakBeingSpotlighted;
- (void)speakStopBeingSpotlighted;

@end

#endif /* IZMMTShareTabSpotlightMgr_h */

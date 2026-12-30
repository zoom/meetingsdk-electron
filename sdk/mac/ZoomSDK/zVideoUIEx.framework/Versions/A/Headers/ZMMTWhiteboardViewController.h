//
//  ZMMTWhiteboardViewController.h
//  zVideoUIEx
//
//  Created by  Devl on 1/5/22.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <zVideoUIBridge/IZMMTWhiteboardMgr.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMConfSession;
@class ZMMTWhiteboardMenuHelper;

@protocol ZMMTForceUpdateProtocol;
@interface ZMMTWhiteboardViewController : ZMMTBaseViewController <ZMMTForceUpdateProtocol, IZMMTWhiteboardViewController>

@property (weak) ZMConfSession* confSession;
@property (nonatomic, readonly) ZMUser *zmUser;
@property (nonatomic, retain, nullable) NSString *docId;
@property (nonatomic, readonly) BOOL canRecord;

@property (nonatomic, readonly) NSWindow* attachedWindow;
@property (nonatomic, readonly) ZMMTWhiteboardMenuHelper *menuHelper;

- (void)startVideo;
- (void)stopVideo;

@end

NS_ASSUME_NONNULL_END

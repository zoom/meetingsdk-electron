//
//  Header.h
//  ChatUI
//
//  Created by Kay Fu on 2023/12/26.
//  Copyright © 2023 Zoom. All rights reserved.
//

@protocol ZMPopOutWindowMgrProtocol <NSObject>

@property (nonatomic, readonly) BOOL isLoaded;

- (void)windowWillPopOut;
- (void)windowDidPopOut;

- (void)windowWillMergeBack;
- (void)windowDidMergeBack;

// Called for auxiliary popouts after the window manager has completed cleanup.
- (void)auxiliaryWindowDidClose:(NSString *)identifier;

@end

//
//  IZMMTShareSlideMgr.h
//  VideoUIBridge
//

#ifndef IZMMTShareSlideMgr_h
#define IZMMTShareSlideMgr_h

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMConfSession;
@class ZMConfSharingSlidePdfToImageAgent;

@protocol IZMMTShareSlideMgrDelegate <NSObject>
- (void)onDocStartShare;
- (NSWindow *)onDocQueryParentWindow;
- (void)onDocStopShare;
- (void)onDocResumeShare;
- (void)startScreenShareDoc;
@end

/**
 * @router ZMMTShared
 */
@protocol IZMMTShareSlideMgr <ZMRoutableObject>
@property (nonatomic, copy) NSString *filePath;
@property (weak) ZMConfSession *confSession;
@property (weak) id<IZMMTShareSlideMgrDelegate> delegate;
@property (readonly) ZMConfSharingSlidePdfToImageAgent *pdfToImageAgent;

- (void)try2InstallAomhost;

- (void)onStartSend;
- (void)onStopSend;

- (void)onConfReady;
- (void)cleanUp;
- (void)onBoShareSourceStatusChanged;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTShareSlideMgr_h */

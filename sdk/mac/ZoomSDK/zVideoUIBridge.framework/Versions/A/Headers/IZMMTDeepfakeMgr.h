//
//  IZMMTDeepfakeMgr.h
//  VideoUIBridge
//
//  Shared interface between VideoUIBridge helpers and the DeepfakeUI manager.
//

#ifndef IZMMTDeepfakeMgr_h
#define IZMMTDeepfakeMgr_h

#import <Foundation/Foundation.h>
#import <Prism/ZMRoutableObject.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMMTDeepfakeMgr <ZMRoutableObject>

@property (nonatomic, assign) BOOL enablePopup;

- (void)onDeepfakeExceptionViewBtnClicked;

- (BOOL)isDeepfakePanelShowing;
- (BOOL)isDeepfakePanelPopout;
- (void)toggleDeepfakeSidePanel;
- (void)openDeepfakeSidePanel;
- (void)requestOpenDeepfakePanelForUserId:(NSUInteger)userId;
- (void)requestOpenDeepfakePanelForUserId:(NSUInteger)userId
                                instType:(NSInteger)instType
                                  roomId:(NSUInteger)roomId;
- (void)closeDeepfakeSidePanel;

@end

NS_ASSUME_NONNULL_END

#endif /* IZMMTDeepfakeMgr_h */

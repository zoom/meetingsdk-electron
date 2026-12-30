//
//  IZMMTCertificationsMgr.h
//  VideoUIBridge
//
//  Copyright © 2026 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMMTCertificationsMgr <ZMRoutableObject>
- (BOOL)isCertificationsButtonNeedShow;
- (BOOL)isCertificationsInSidePanel;
- (BOOL)isCertificationsShowing;
- (void)showCertifications;
- (void)closeCertifications;
- (void)popoutCertifications;
- (void)dockCertifications;
- (void)onConfReady;
@end

NS_ASSUME_NONNULL_END

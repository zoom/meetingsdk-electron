#ifndef IZoomSDKZUIDisclaimerEvent_h
#define IZoomSDKZUIDisclaimerEvent_h

#include <stdint.h>

#ifdef __cplusplus

namespace ns_zm_conf_universal_ui {
struct UuiCustomDisclaimerId;
}

NS_ASSUME_NONNULL_BEGIN

// Receives lifecycle events only after zUI has applied them to its disclaimer
// windows. Standalone events carry the complete ID supplied by zUI.
@protocol IZoomSDKZUIDisclaimerEvent <ZMRoutableObject>

- (void)onZUIConsolidatedCustomDisclaimerShown;
- (void)onZUIConsolidatedCustomDisclaimerUpdated:(uint32_t)updateTypes;
- (void)onZUIConsolidatedCustomDisclaimerClosed;

- (void)onZUIStandaloneCustomDisclaimerShown:(const ns_zm_conf_universal_ui::UuiCustomDisclaimerId&)disclaimerID;
- (void)onZUIStandaloneCustomDisclaimerUpdated:(const ns_zm_conf_universal_ui::UuiCustomDisclaimerId&)disclaimerID;
- (void)onZUIStandaloneCustomDisclaimerClosed:(const ns_zm_conf_universal_ui::UuiCustomDisclaimerId&)disclaimerID;
@end

NS_ASSUME_NONNULL_END
#endif // __cplusplus

#endif /* IZoomSDKZUIDisclaimerEvent_h */

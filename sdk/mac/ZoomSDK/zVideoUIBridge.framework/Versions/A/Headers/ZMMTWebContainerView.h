//
//  ZMMTWebContainerView.h
//  zVideoUIBridge
//

#import "ZMMTBaseView.h"

NS_ASSUME_NONNULL_BEGIN

// Hosts an embedded web view as a single keyboard access group.
// Tab stops on this container; Return moves focus into the web content;
// Tab from inside the web content leaves through the window key view loop.
@interface ZMMTWebContainerView : ZMMTBaseView

@end

NS_ASSUME_NONNULL_END

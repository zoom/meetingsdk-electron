#pragma once

#include <functional>
#include <memory>
#include "zUIClient/zUI_stdafx.h"

namespace zui {

// Release the token to cancel a pending callback. Callbacks run once on the
// main queue, asynchronously even if the provider is already available.
// This observes the provider itself, independently of other group members.
// Returns an empty token if the readiness callback could not be registered.
using ZUIClientExReadyToken = std::shared_ptr<void>;
ZUIClient_API ZUIClientExReadyToken WhenZUIClientExReady(
    std::function<void()> on_ready);

} // namespace zui

#ifndef _ZUI_MODULE_PCH_H_
#define _ZUI_MODULE_PCH_H_

#if defined _WIN32
#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers
#endif

#if (defined ANDROID || defined _WIN32 ||  defined __MACOS__ || defined __LINUX_CLIENT__)
#include "cmmlib/CmmLogging.h"
#include "cmmlib/CmmThread.h"
#include "cmmlib/CmmAppContext.h"
#endif

#if defined _WIN32
#if defined zUIClient_EXPORTS || defined zUIClientEx_EXPORTS
#define ZUIClient_API __declspec(dllexport)
#elif defined zUIClient_IMPORTS || defined zUIClientEx_IMPORTS
#define ZUIClient_API __declspec(dllimport)
#else
#define ZUIClient_API
#endif
#else
#define ZUIClient_API __attribute__((visibility("default")))
#endif

#if defined(_WIN32)
// Classes marked ZUIClientEx_Internal_API are implemented in zUIClientEx.dll.
// Only zUIClientEx exports them. zUIClient must neither export nor import them:
// exporting would make zUIClient emit their vtables and require symbols that
// live in zUIClientEx (LNK2001), and importing would make zUIClient depend on
// zUIClientEx, which itself links zUIClient.
#if defined zUIClientEx_EXPORTS
#define ZUIClientEx_Internal_API __declspec(dllexport)
#elif defined zUIClient_EXPORTS
#define ZUIClientEx_Internal_API
#elif defined zUIClient_IMPORTS || defined zUIClientEx_IMPORTS
#define ZUIClientEx_Internal_API __declspec(dllimport)
#else
#define ZUIClientEx_Internal_API
#endif
#else
#define ZUIClientEx_Internal_API ZUIClient_API
#endif

#endif //_ZUI_MODULE_PCH_H_

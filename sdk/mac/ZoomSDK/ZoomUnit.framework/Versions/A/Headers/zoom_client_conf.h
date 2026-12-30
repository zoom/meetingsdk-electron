#pragma once

#ifndef ZOOM_CLIENT_CONFIGURATION_H_
#define ZOOM_CLIENT_CONFIGURATION_H_

//#define BUILD_FOR_ZOOM_CHINESE
// #define BUILD_FOR_MIMO
//#define BUILD_FOR_RINGCENTRAL
//#define BUILD_FOR_BT
//#define BUILD_FOR_TELUS
//#define BUILD_FOR_ATT
//#define BUILD_FOR_BBM
//#define  BUILD_FOR_BROADVIEW
//#define BUILD_FOR_BBM
//#define BUILD_FOR_BSC
//#define BUILD_FOR_ZOOM
//#define BUILD_FOR_BIZCONF
//#define BUILD_FOR_ZHUMU
//#define BUILD_FOR_ZHUMU

#include "buildtime_client_config.h"
#include "common_def.h"
#include "CmmOsDef.h"

#if defined(_WIN32) && defined(BUILD_FOR_NORMAL_CLIENT)
#define ENABLE_CLIENT_WMI
#endif

// Feature gate for the SafeLogic OpenSSL FIPS migration work.
#ifndef ENABLE_SAFELOGIC_OPENSSL_FIPS
#define ENABLE_SAFELOGIC_OPENSSL_FIPS
#endif

#if defined(ENABLE_SAFELOGIC_OPENSSL_FIPS)
// Shared state for the PT-owned Gov-meeting one-time FIPS flow.
#define KEY_SAFELOGIC_FIPS_PENDING_GOV_MEETING_URL \
    "com.zoom.client.safelogic.fips.pending_gov_meeting_url"
#define KEY_SAFELOGIC_FIPS_PENDING_GOV_MEETING_WAIT_FOR_LOGIN \
    "com.zoom.client.safelogic.fips.pending_gov_meeting_wait_for_login"
#define KEY_SAFELOGIC_FIPS_GOV_MEETING_RESTART_BYPASS \
    "com.zoom.client.safelogic.fips.gov_meeting_restart_bypass"
#define KEY_SAFELOGIC_FIPS_GOV_MEETING_REPLAY_REQUESTED \
    "com.zoom.client.safelogic.fips.gov_meeting_replay_requested"
#define SAFELOGIC_FIPS_GOV_MEETING_RESTART_REASON \
    "SafeLogicFipsGovMeetingRestart"
#define VALUE_SAFELOGIC_FIPS_GOV_MEETING_RESTART_BYPASS "1"
#define VALUE_SAFELOGIC_FIPS_GOV_MEETING_REPLAY_REQUESTED "1"

// Meeting-scoped FIPS transition state.  These values live in the meeting's
// LCP and are intentionally not app-global pending-URL state.  The LCP is
// carried across Video replacement/failover and is removed when the meeting
// ends.
#define KEY_SAFELOGIC_FIPS_MEETING_NEED_FIPS \
    "com.zoom.client.safelogic.fips.meeting.need_fips"
#define KEY_SAFELOGIC_FIPS_MEETING_TARGET_DOMAIN \
    "com.zoom.client.safelogic.fips.meeting.target_domain"
// Single-process restart recovery must preserve an authenticated join.
#define KEY_SAFELOGIC_FIPS_MEETING_WAIT_FOR_LOGIN \
    "com.zoom.client.safelogic.fips.meeting.wait_for_login"
// Set on an LCP preserved across a Gov sign-in domain switch. PT consumes this
// marker before dispatching the meeting restart-and-rejoin.
#define KEY_SAFELOGIC_FIPS_DOMAIN_SWITCH_MEETING_REJOIN \
    "com.zoom.client.safelogic.fips.domain_switch.meeting_rejoin"
#define KEY_SAFELOGIC_FIPS_DOMAIN_SWITCH_WAIT_FOR_LOGIN \
    "com.zoom.client.safelogic.fips.domain_switch.wait_for_login"
// Preserve the previous non-FIPS mode for meetings when Gov meeting FIPS
// enforcement is disabled, even though PT itself has entered FIPS mode.
#define KEY_SAFELOGIC_FIPS_DOMAIN_SWITCH_FORCE_NON_FIPS \
    "com.zoom.client.safelogic.fips.domain_switch.force_non_fips"
// PT-side temp display name preserved across the FIPS domain switch restart.
#define KEY_SAFELOGIC_FIPS_DOMAIN_SWITCH_TEMP_DISPLAY_NAME \
    "com.zoom.client.safelogic.fips.domain_switch.temp_display_name"
#define VALUE_SAFELOGIC_FIPS_MEETING_NEED_FIPS "1"
// Explicit user choice for this meeting; it does not indicate FIPS mode.
#define KEY_SAFELOGIC_FIPS_MEETING_CONTINUE_WITHOUT_FIPS \
    "com.zoom.client.safelogic.fips.meeting.continue_without_fips"
// Set when this meeting has already triggered a FIPS restart-and-rejoin. A
// restarted process that still needs FIPS must fail the join instead of
// restarting again. Cleared when the meeting is transferred to another client.
#define KEY_SAFELOGIC_FIPS_MEETING_HAS_RESTARTED \
    "com.zoom.client.safelogic.fips.meeting.has_restarted_for_fips"
#endif

// IOS_NSURLSESSION_SUPPORT gates the iOS NSURLSession upload/transport path.
// Scope intentionally narrowed: BUILD_FOR_MIMO and BUILD_FOR_ZPCONTROLLER (iPad ZR/ZRC)
// builds were observed to crash on this path (see crash in zNetHttpRequestEmitter::DoCallback)
// and are excluded until that issue is fully understood.
#if defined(__IOS__) && !defined(__WATCHOS__) && (!defined BUILD_FOR_MIMO) && (!defined BUILD_FOR_ZPCONTROLLER)
#ifndef IOS_NSURLSESSION_SUPPORT
#define IOS_NSURLSESSION_SUPPORT
#endif
#endif

// Enable bounded container-cycle DFS only in diagnostic builds.
#ifndef ZPROTOCODEC_ENABLE_CYCLE_CHECK
#define ZPROTOCODEC_ENABLE_CYCLE_CHECK 0
#endif

#ifndef  BUILD_FOR_CLIENT_SDK
//temp solution for Zoom Apps, currently only support in Mac/Win. ENABLE_ZAPP will be removed in future. // 1/12/2021

#if (defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 ) || defined _M_ARM64)
#   define WIN_ZOOMAPP
#elif (defined ( _WIN64 ) || defined ( __WIN64__ ) || defined ( WIN64 ) || defined _M_ARM64)
#   define WIN_ZOOMAPP
#endif

#define ZPROTOCODEC_ENABLE_OBJECT_POOL 1

#if (((defined WIN_ZOOMAPP) || (defined __MACOS__) || (defined ENABLE_ANDROID_CLIENT_ZAPP) || (defined __IOS__ && !defined(__WATCHOS__)) || (defined __LINUX_CLIENT__ && !defined BUILD_FOR_CLIENT_SDK)) && (!defined BUILD_FOR_MIMO) && (!defined BUILD_FOR_ZPCONTROLLER))
#ifndef ENABLE_ZAPP
    #define ENABLE_ZAPP
#endif
#endif

#ifndef ENABLE_ZAPP
#if ((defined BUILD_FOR_MIMO) || (defined BUILD_FOR_ZPCONTROLLER))
#   define ENABLE_ZAPP
#endif
#endif

#if (defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 ) || defined _M_ARM64)
#   define WIN_CCI
#elif (defined ( _WIN64 ) || defined ( __WIN64__ ) || defined ( WIN64 ) || defined _M_ARM64)
#   define WIN_CCI
#endif

#if (((defined __IOS__ && !defined(__WATCHOS__)) || (defined CMM_ANDROID) || (defined WIN_CCI) || (defined __MACOS__) || (defined __LINUX_CLIENT__ && !defined BUILD_FOR_CLIENT_SDK)) && (!defined BUILD_FOR_MIMO))
#ifndef ENABLE_ZOOM_CCI
   #define ENABLE_ZOOM_CCI
#endif
#if defined __MACOS__
    #define USE_ZCC_DELEGATE
#endif
#endif

#if (defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 ) || defined _M_ARM64)
#   define WIN_SIMULIVE_FROM_LOBBY
#elif (defined ( _WIN64 ) || defined ( __WIN64__ ) || defined ( WIN64 ) || defined _M_ARM64)
#   define WIN_SIMULIVE_FROM_LOBBY
#endif

#if (((defined WIN_SIMULIVE_FROM_LOBBY) || (defined __MACOS__)) && (!defined BUILD_FOR_MIMO))
#define ENABLE_ZOOM_SIMULIVE_FROM_LOBBY
#endif

#if (defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 ) || defined (_M_ARM64) )
#   define WIN_BOOKINGS
#elif (defined ( _WIN64 ) || defined ( __WIN64__ ) || defined ( WIN64 ) || defined (_M_ARM64) )
#   define WIN_BOOKINGS
#endif

#if (((defined WIN_BOOKINGS) || (defined __MACOS__) || (defined (__LINUX_CLIENT__))) && (!defined BUILD_FOR_MIMO) && (!defined BUILD_FOR_ZPCONTROLLER) && (!defined __XROS__))
   #define ENABLE_ZOOM_BOOKINGS
#endif

#if (defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 ) || defined (_M_ARM64) )
#   define WIN_Calendar
#elif (defined ( _WIN64 ) || defined ( __WIN64__ ) || defined ( WIN64 ) || defined (_M_ARM64) )
#   define WIN_Calendar
#endif

#if ((defined WIN_Calendar) || (defined __MACOS__) || (defined ENABLE_ANDROID_CLIENT_ZCALENDAR) || (defined(__IOS__) && !defined(__WATCHOS__)) || (defined __LINUX_CLIENT__ && !defined BUILD_FOR_CLIENT_SDK)) ||  (defined BUILD_FOR_MIMO) || (defined BUILD_FOR_ZPCONTROLLER)
#ifndef ENABLE_ZOOM_CALENDAR
   #define ENABLE_ZOOM_CALENDAR
#endif
#endif

#if defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 )
#   define WIN_MailClient
#elif defined ( _WIN64 ) || defined ( __WIN64__ ) || defined ( WIN64 )
#   define WIN_MailClient
#endif

#if (((defined WIN_MailClient) || (defined __MACOS__) || (defined ENABLE_ANDROID_CLIENT_ZMAIL) || (defined __IOS__ && !defined(__WATCHOS__)) || (defined __LINUX_CLIENT__ && !defined BUILD_FOR_CLIENT_SDK)) && (!defined BUILD_FOR_MIMO) && (!defined BUILD_FOR_ZPCONTROLLER))
#ifndef ENABLE_MAILCLIENT_SERVICE
   #define ENABLE_MAILCLIENT_SERVICE
#endif
#endif

#if (defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 ) || defined _M_ARM64)
#   define WIN_ZOOM_CHAT_JS
#elif (defined ( _WIN64 ) || defined ( __WIN64__ ) || defined ( WIN64 ) || defined _M_ARM64)
#   define WIN_ZOOM_CHAT_JS
#endif

#if (((defined WIN_ZOOM_CHAT_JS) || (defined __MACOS__) || (defined __LINUX_CLIENT__)) && (!defined BUILD_FOR_MIMO))
	#define ENABLE_ZOOM_CHAT_JS
#endif

#if (defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 ) || defined _M_ARM64)
#   define WIN_ZOOM_SPACES
#elif (defined ( _WIN64 ) || defined ( __WIN64__ ) || defined ( WIN64 ) || defined _M_ARM64)
#   define WIN_ZOOM_SPACES
#endif

#if (((defined __MACOS__) || (defined WIN_ZOOM_SPACES) || (defined __LINUX_CLIENT__) || ((defined __IOS__) && !defined(__XROS__) && !defined __WATCHOS__)) && (!defined BUILD_FOR_MIMO) && (!defined BUILD_FOR_ZPCONTROLLER))
#ifndef ENABLE_ZOOM_SPACES
    #define ENABLE_ZOOM_SPACES
#endif
#endif

#else
#if !defined(BUILD_FOR_LITE_SDK) && !defined(__LINUX_CLIENT__)
#define ENABLE_ZAPP
#endif
#endif//BUILD_FOR_CLIENT_SDK

#if !defined(BUILD_FOR_CLIENT_SDK) && !defined(__WATCHOS__)
#define ZOOM_MESH_ENABLE
#endif


#if !defined(BUILD_FOR_ZPCONTROLLER) && !defined(BUILD_FOR_CLIENT_SDK)
#if defined(_WIN32) || defined(__WIN32__) || defined(WIN32) || defined(_WIN64) || defined(__WIN64__) || defined(WIN64) || defined(_M_ARM64)
#define ENABLE_ZOOM_DIAGNOSTIC
#elif (defined __MACOS__) || (defined __LINUX_CLIENT__)
#define ENABLE_ZOOM_DIAGNOSTIC
#elif (defined __IOS__) || (defined CMM_ANDROID)
#define ENABLE_ZOOM_DIAGNOSTIC_MOBILE
#endif
#endif

#if !defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_ZPCONTROLLER) && !defined(BUILD_FOR_VDI) && !defined(BUILD_FOR_CLIENT_SDK)
#if ((defined CMM_WIN ) || (defined __MACOS__) || (defined __LINUX_CLIENT__)) && !defined(BUILD_FOR_MINIPACKAGE)
#define ENABLE_ZOOM_REQUESTLIFECYDLE_MONITOR
#endif
#endif

#if !defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_ZPCONTROLLER) && !defined(BUILD_FOR_VDI) && !defined(BUILD_FOR_CLIENT_SDK)
#if ((defined CMM_WIN ) || (defined __MACOS__) || (defined __IOS__) || (defined CMM_ANDROID) || (defined __LINUX_CLIENT__)) && !defined(BUILD_FOR_MINIPACKAGE)
#define BUILD_FOR_FILE_XFER_ENABLE
#endif
#endif

#ifndef BUILD_FOR_LITE_SDK
#define ENABLE_DAL_FEATURE
#endif

#if (defined ( _WIN32 ) || defined ( __WIN32__ ) || defined ( WIN32 ) || defined _M_ARM64) && defined(BUILD_FOR_ZPCONTROLLER)
#define BUILD_FOR_WIN_ZPCONTROLLER
#endif

#if !defined(BUILD_FOR_LITE_SDK) && !defined(BUILD_FOR_MINIPACKAGE) && !defined(BUILD_FOR_WIN_ZPCONTROLLER)
#define ENABLE_LOCAL_DNS_CACHE
#endif

#if !defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_ZPCONTROLLER) && !defined(BUILD_FOR_CLIENT_SDK) && !defined(BUILD_FOR_LITE_SDK)
#define ENABLE_ASYNC_KV_OPERATION
#endif

#if (defined ENABLE_DAL_FEATURE) && (defined ENABLE_ASYNC_KV_OPERATION)
#define ENABLE_DAL_KV_MODE
#endif

#if (defined BUILD_FOR_MIMO) || (defined BUILD_FOR_ZPCONTROLLER)
#define ENABLE_VOICE_COMMAND_SERVICE
#endif


#if (!defined CMM_ANDROID) && (defined(ZOOM_DEBUG) || defined(BUILD_FOR_MIMO) || defined(BUILD_FOR_ZPCONTROLLER) || defined(BUILD_FOR_CLIENT_SDK))
#define ENABLE_NET_COMPOUND_ABILITY
#endif

#if !defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_ZPCONTROLLER) && !defined(BUILD_FOR_VDI) && !defined(BUILD_FOR_CLIENT_SDK)
#if defined(_WIN32) || defined(__WIN32__) || defined(WIN32) || defined(_WIN64) || defined(__WIN64__) || defined(WIN64) || defined(_M_ARM64)
#define USE_HUDDLE_DELEGATE
#elif defined(__MACOS__)
#define USE_HUDDLE_DELEGATE
#define USE_INDEPENDENCE_PROCESS
#endif
#endif

#if !defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_ZPCONTROLLER) && !defined(BUILD_FOR_CLIENT_SDK)
#if defined(WIN32) || defined(__MACOS__) || defined(__LINUX_CLIENT__)
#define ENABLE_WORKVIVO
#endif
#endif

#if !defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_ZPCONTROLLER) && !defined(BUILD_FOR_VDI) && !defined(BUILD_FOR_CLIENT_SDK) && !defined(BUILD_FOR_ZP_PLUGIN)
#if (defined WIN32) || (defined __MACOS__)
#define ENABLE_BACKGROUND_UPDATE_SCHEDULE
// Async proxy resolution feature - only available on Windows and Mac
// where ZoomProxy library is linked
#define FEATURE_ASYNC_PROXY_RESOLVE
#endif
#endif

#if defined(ZOOM_DEBUG) && !defined(BUILD_FOR_CLIENT_SDK)
#if !defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_ZPCONTROLLER) && !defined(BUILD_FOR_VDI)
#define BUILD_FOR_TA
#endif
#endif

#if !defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_CLIENT_SDK)
#ifndef ENABLE_ZOOM_RATELIMIT_V2
#define ENABLE_ZOOM_RATELIMIT_V2
#endif
#endif

#if (defined CMM_WIN || defined CMM_ANDROID) && (defined BUILD_FOR_ZPCONTROLLER)
#define ZOOM_DYNAMIC_LIBRARY_IMPLICIT_DEPENDENCY
#endif

#if defined __IOS__ || defined _BB10_ || defined __LINUX_CLIENT__
#define ZOOM_LIBRARY_STATIC_DEPENDENCY
#endif

#if !defined(BUILD_FOR_MIMO) && !defined __LINUX_CLIENT__
#define ENABLE_SIPCALL_THIRDPARTY_INTEGRATION 1 // Avaya, Mitel, Unify
#endif

#ifdef __XROS__
#define ENABLE_VISIONPRO_3DMODEL
#endif

#if defined(BUILD_FOR_ZPCONTROLLER_IOS) || defined(BUILD_FOR_LITE_SDK) || defined(BUILD_FOR_ZOOM_RC_APP)
#define DISABLE_ZMDB_STORAGE
#endif

#if defined(ZOOM_DEBUG) && !defined(BUILD_FOR_ZPA) && !defined(BUILD_FOR_FLYWEIGHT_VSDK)
#define ENABLE_EVENT_LOGGER
#endif

#if defined(ZOOM_DEBUG) || defined(BUILD_FOR_CLIENT_SDK) || defined(BUILD_FOR_DOGFOOD)
#define ENABLE_WRITE_EVENT_LOG_TO_FILE
#endif

#if (defined BUILD_FOR_CLIENT_SDK)
#if (defined ENABLE_WRITE_EVENT_LOG_TO_FILE)
#undef ENABLE_WRITE_EVENT_LOG_TO_FILE
#endif
#endif

#ifdef BUILD_FOR_VDI
#define ENABLE_VB_WHITELIST
#endif

#define ENABLE_PROTO_CODEC

#if ((defined CMM_WIN) && (defined BUILD_FOR_NORMAL_CLIENT)) || (defined BUILD_FOR_VDI)
#define ENABLE_POWER_SAVER_MODE
#endif

#if ((defined CMM_WIN) || (defined __MACOS__) || (defined __IOS__)) && (defined BUILD_FOR_NORMAL_CLIENT)
#define ENABLE_VIDEO_MODEL_DYNAMIC_DOWNLOAD
#endif

#if (defined ENABLE_ZOOM_DIAGNOSTIC) && (!defined __LINUX_CLIENT__)
#define ENABLE_MTR_AUTO_DETECT
#endif

#define ENABLE_EVENTDATABASE_FTS

#if (defined CMM_ANDROID) && ((defined BUILD_FOR_META) || (defined BUILD_FOR_GXR))
#define BUILD_FOR_ANDROID_VR
#endif

#if (defined(__MACOS__)) && (defined BUILD_FOR_NORMAL_CLIENT)
#define ENABLE_DELAY_ON_CALL_STATUS_IDLE
#endif

#if (defined(CMM_WIN) && (defined(BUILD_FOR_NORMAL_CLIENT) || defined(BUILD_FOR_VDI))) || (defined(__MACOS__) && defined(BUILD_FOR_NORMAL_CLIENT))
#define ENABLE_UNIFIED_SETTING
#define ENABLE_MEETING_PS_FAKE_IPC
#elif defined(CMM_WIN) && defined(BUILD_FOR_CLIENT_SDK) && !defined(BUILD_FOR_LITE_SDK)
#define ENABLE_UNIFIED_SETTING
#endif

#if defined(CMM_WIN) && (defined(BUILD_FOR_NORMAL_CLIENT) || defined(BUILD_FOR_VDI) || (defined(BUILD_FOR_MIMO) && !defined(BUILD_FOR_WINZRC) && !defined(BUILD_FOR_ZPCONTROLLER)))
#define ENABLE_MCM_SERVICE
#endif

#if ((defined(CMM_WIN) && (defined(BUILD_FOR_NORMAL_CLIENT) || defined(BUILD_FOR_MIMO) || defined(BUILD_FOR_VDI))) || \
     ((defined(CMM_WIN) && defined BUILD_FOR_CLIENT_SDK) && (!defined BUILD_FOR_LITE_SDK)) || \
     (defined(CMM_ANDROID) && defined(BUILD_FOR_MIMO)))
#define ENABLE_DELAY_CLEANUP_CONF
#endif

#if (defined(CMM_WIN) || defined(__MACOS__)) && defined(BUILD_FOR_NORMAL_CLIENT)
#define ENABLE_ONDEMAND_COMPONENT_DOWNLOAD
#endif

#if (defined CMM_WIN) && (!defined BUILD_FOR_MIMO) && (!defined BUILD_FOR_ZPCONTROLLER)
#define ENABLE_WIN_ONE_RENDER
#endif

#if (defined BUILD_FOR_CLIENT_SDK) || ((defined (CMM_WIN) || defined(__MACOS__) || defined(__LINUX_CLIENT__)) && (defined BUILD_FOR_NORMAL_CLIENT))
#define ENABLE_VIDEO_AUTO_FRAMING
#endif

#if (defined (CMM_WIN) || defined(__MACOS__) || defined(__LINUX_CLIENT__)) && (defined BUILD_FOR_NORMAL_CLIENT)
#define ENABLE_VIDEO_AUTO_FRAMING_FOR_CLIENT
#endif

#if !(defined DISABLE_ZMDB_STORAGE)
#define ENABLE_DYNAMIC_QUERY_TIMEZONE
#endif

#if defined(BUILD_FOR_NORMAL_CLIENT) || defined(BUILD_FOR_VDI)
#define ENABLE_ZOOM_PROCESS_INFO_COLLECTOR
#endif

#if defined(BUILD_FOR_NORMAL_CLIENT)
#define ENABLE_ZOOM_PERFORMANCE_INFO_COLLECTOR
#endif

#if (defined (CMM_WIN) || defined (__MACOS__) || defined (__LINUX_CLIENT__)) && (defined (BUILD_FOR_NORMAL_CLIENT) || defined (BUILD_FOR_VDI))
#define ENABLE_WEBVIEW_RECYCLE
#endif

#if  ((defined __MACOS__) || (defined BUILD_FOR_ZPA) || (defined CMM_ANDROID)) && (!defined BUILD_FOR_CLIENT_SDK)
#define ENABLE_DB_KEY_SYNC
#endif

#if (defined CMM_WIN || defined __MACOS__ || defined __LINUX_CLIENT__) && (defined(ZOOM_DEBUG) || defined(BUILD_FOR_DOGFOOD)) && (defined BUILD_FOR_NORMAL_CLIENT || defined BUILD_FOR_VDI)
#define ENABLE_STORAGE_MANAGEMENT
#endif

#if (defined __MACOS__ || defined CMM_WIN) && (defined BUILD_FOR_NORMAL_CLIENT || defined BUILD_FOR_CLIENT_SDK)
#define ENABLE_PHOTOREALISTIC_AVATAR
#endif

#if (defined BUILD_FOR_DOGFOOD || defined ZOOM_DEBUG) && !defined BUILD_FOR_CLIENT_SDK && !defined __WATCHOS__
#define ENABLE_MCP_TOOL
#endif

#if ((defined BUILD_FOR_DOGFOOD || defined ZOOM_DEBUG) && defined(BUILD_FOR_NORMAL_CLIENT))
#define ENABLE_RUNTIME_MONITOR
#endif

#if ((defined(CMM_WIN) || defined(__MACOS__) || defined(CMM_ANDROID)) && defined(BUILD_FOR_NORMAL_CLIENT)) 
#define SUPPORT_ONDEMAND_DOWNLOAD_PLUGIN
#endif

#if defined(CMM_WIN) && (defined(BUILD_FOR_NORMAL_CLIENT) || (defined(BUILD_FOR_VDI) && (defined(BUILD_FOR_DOGFOOD) || defined(ZOOM_DEBUG))))
#define ENABLE_MSI_BIN_PAYLOAD
#endif

#if defined(ENABLE_BACKGROUND_UPDATE_SCHEDULE) && defined(ENABLE_MSI_BIN_PAYLOAD) && (defined(BUILD_FOR_DOGFOOD) || defined(ZOOM_DEBUG))
#define ENABLE_MSI_BACKGROUND_UPDATE
#endif

#if (defined __MACOS__ || defined CMM_WIN) && (defined BUILD_FOR_NORMAL_CLIENT)
#define ENABLE_POSE_CORRECTION
#endif

#if (defined __MACOS__ || defined CMM_WIN || defined __LINUX_CLIENT__)  \
    && defined(BUILD_FOR_NORMAL_CLIENT) \
    && defined(ENABLE_ZOOM_REQUESTLIFECYDLE_MONITOR)
#define ENABLE_REQUEST_LIFECYCLE_HOURLY_STATS
#endif

// Macro for Snac  ----------------------------------------- Begin
#if (defined(_WIN32) || defined(__MACOS__))     \
    && !defined(BUILD_FOR_MIMO)                 \
    && !defined(BUILD_FOR_VDI)                  \
    && !defined(BUILD_FOR_CLIENT_SDK)           \
    && !defined(BUILD_FOR_ZPA)

    #define ENABLE_SNAC_MCM                             1

    // TODO(lawton.su) Debug options ----------------------------------------------- begin
#if ENABLE_SNAC_MCM
    #define SNAC_DEBUG_DUAL_STREAM_RTP_MCM              0           // 1: dual stream information is in rtp extesion for debug,        it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_INFO_ERR_MCM           0           // 1: print error rtp info, which contains rtp bytes for debug,    it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_INFO_NOERR_MCM         0           // 1: print rtp info, which contains rtp bytes for debug,          it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_NO_PACK_SEND           0           // 1: print rtp that not send for debug,                           it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_SEND_EVERY_PACK        0           // 1: print every tx rtp that send for debug,                      it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_RECV_EVERY_PACK        0           // 1: print every rx rtp that send for debug,                      it should be `0` for customers.
    #define SNAC_DEBUG_SUITABLE_ALL_CPU                 0           // 1: assume aicodec is suitable for all cpu,                      it should be `0` for customers.
#else
    #define SNAC_DEBUG_DUAL_STREAM_RTP_MCM              0           // 1: dual stream information is in rtp extesion for debug,        it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_INFO_ERR_MCM           0           // 1: print error rtp info, which contains rtp bytes for debug,    it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_INFO_NOERR_MCM         0           // 1: print rtp info, which contains rtp bytes for debug,          it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_NO_PACK_SEND           0           // 1: print rtp that not send for debug,                           it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_SEND_EVERY_PACK        0           // 1: print every tx rtp that send for debug,                      it should be `0` for customers.
    #define SNAC_DEBUG_PRINT_RTP_RECV_EVERY_PACK        0           // 1: print every rx rtp that send for debug,                      it should be `0` for customers.
    #define SNAC_DEBUG_SUITABLE_ALL_CPU                 0           // 1: assume aicodec is suitable for all cpu,                      it should be `0` for customers.
#endif // ENABLE_SNAC_MCM
    // TODO(lawton.su) Debug options ----------------------------------------------- end

    #define SNAC_PAYLOAD_TYPE_LOWBANDWIDTH_TCP          121
    #define SNAC_PAYLOAD_TYPE_NORMAL                    118

#endif

// used by interface structs in ssb_audio_sdk.h, so it must be defined on all platforms
#ifndef SNAC_TIMEOUT_REPORT_SAMPLES
#define SNAC_TIMEOUT_REPORT_SAMPLES                     5
#endif

// Macro for Snac  ----------------------------------------- End

// dont define the macro after this line!!!
#endif //ZOOM_CLIENT_CONFIGURATION_H_

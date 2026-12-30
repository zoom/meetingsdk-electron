#pragma once
#include "zoom_native_sdk_wrap_core_def.h"
#include "zoom_sinks_wrap_class.h"

class ZMeetingReminderWrap
{
public:
	ZMeetingReminderWrap();
	virtual ~ZMeetingReminderWrap();
	void Init();
	void Uninit();
	void ClearHandlers();
	void SetSink(ZNativeSDKMeetingReminderWrapSink* pSink);

	ZNSDKError Ignore(unsigned int handlerId = 0);
	ZNSDKError Accept(unsigned int handlerId = 0);
	ZNSDKError Decline(unsigned int handlerId = 0);

	ZNSDKError SetEnableOption(ZNFeatureEnableOption option);
	ZNSDKError StartEnable();
	ZNSDKError DeclineEnable(bool bDeclineAll);
	ZNSDKError IgnoreEnable();

	ZNSDKError SetHideFeatureDisclaimers(unsigned int handlerId = 0);
	ZNSDKError SetMultiReminderDisclaimerUIConfig(int left, int top, ZoomSTRING parentWindowHandle, unsigned long backgroundColor);
	ZNSDKError UpdateMultiReminderDisclaimerUI();

	//callback
	void onReminderNotify(ZNMeetingReminderContent content);
	void onEnableReminderNotify(ZNMeetingReminderContent content);
	
private:
	ZNativeSDKMeetingReminderWrapSink* m_pSink;
};

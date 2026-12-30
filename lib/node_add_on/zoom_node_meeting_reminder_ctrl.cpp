#include "zoom_node_meeting_reminder_ctrl.h"

namespace {
// Zero is reserved for the legacy no-argument action on the latest callback.
bool GetReminderHandlerId(const v8::FunctionCallbackInfo<v8::Value>& args, unsigned int& handlerId)
{
    handlerId = 0;
    if (args.Length() == 0)
        return true;
    if (args.Length() != 1 || !args[0]->IsUint32())
        return false;
    if (!args[0]->Uint32Value(args.GetIsolate()->GetCurrentContext()).To(&handlerId))
        return false;
    return handlerId != 0;
}
}

ZoomNodeMeetingReminderCtrlWrap::ZoomNodeMeetingReminderCtrlWrap()
{
	_g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().SetSink(&ZoomNodeSinkWrapMgr::GetInst().m_meetingReminderWrapSink);
}

ZoomNodeMeetingReminderCtrlWrap::~ZoomNodeMeetingReminderCtrlWrap()
{
	_g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().SetSink(NULL);
}
void ZoomNodeMeetingReminderCtrlWrap::Ignore(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	unsigned int handlerId = 0;
	ZNSDKError err = GetReminderHandlerId(args, handlerId)
		? _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().Ignore(handlerId)
		: ZNSDKERR_INVALID_PARAMETER;
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::Accept(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	unsigned int handlerId = 0;
	ZNSDKError err = GetReminderHandlerId(args, handlerId)
		? _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().Accept(handlerId)
		: ZNSDKERR_INVALID_PARAMETER;
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::Decline(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	unsigned int handlerId = 0;
	ZNSDKError err = GetReminderHandlerId(args, handlerId)
		? _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().Decline(handlerId)
		: ZNSDKERR_INVALID_PARAMETER;
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::SetOnReminderNotifyCB(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	ZNSDKError err = ZNSDKERR_SUCCESS;
	do
	{
		if (args.Length() < 1) {
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}
		if (args[0]->IsNull())
		{
			ZoomNodeSinkHelper::GetInst().onReminderNotify.Clear();
			break;
		}
		if (!args[0]->IsFunction())
		{
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}

		v8::Local<v8::Function> cbfunc = v8::Local<v8::Function>::Cast(args[0]);
		ZoomNodeSinkHelper::GetInst().onReminderNotify.Reset(isolate, cbfunc);

	} while (false);

	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}

void ZoomNodeMeetingReminderCtrlWrap::SetEnableOption(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	ZNSDKError err = ZNSDKERR_SUCCESS;
	do
	{
		com::electron::sdk::proto::SetEnableOptionParams proto_params;
		if (!SetProtoParam<com::electron::sdk::proto::SetEnableOptionParams >(args, proto_params))
		{
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}
		if (!proto_params.has_option())
		{
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}
		ZNFeatureEnableOption _zn_option = (ZNFeatureEnableOption)proto_params.option();

		err = _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().SetEnableOption(_zn_option);
	} while (false);
	
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::StartEnable(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	ZNSDKError err = _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().StartEnable();
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::DeclineEnable(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	ZNSDKError err = ZNSDKERR_SUCCESS;
	do
	{
		com::electron::sdk::proto::DeclineEnableParams proto_params;
		if (!SetProtoParam<com::electron::sdk::proto::DeclineEnableParams >(args, proto_params))
		{
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}
		if (!proto_params.has_bdeclineall())
		{
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}
		bool _bDeclineAll;
		convertBool(proto_params.bdeclineall(), _bDeclineAll);

		err = _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().DeclineEnable(_bDeclineAll);
	} while (false);
	
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::IgnoreEnable(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	ZNSDKError err = _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().IgnoreEnable();
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::SetOnEnableReminderNotifyCB(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	ZNSDKError err = ZNSDKERR_SUCCESS;
	do
	{
		if (args.Length() < 1) {
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}
		if (args[0]->IsNull())
		{
			ZoomNodeSinkHelper::GetInst().onEnableReminderNotify.Clear();
			break;
		}
		if (!args[0]->IsFunction())
		{
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}

		v8::Local<v8::Function> cbfunc = v8::Local<v8::Function>::Cast(args[0]);
		ZoomNodeSinkHelper::GetInst().onEnableReminderNotify.Reset(isolate, cbfunc);

	} while (false);

	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::SetHideFeatureDisclaimers(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	unsigned int handlerId = 0;
	ZNSDKError err = GetReminderHandlerId(args, handlerId)
		? _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().SetHideFeatureDisclaimers(handlerId)
		: ZNSDKERR_INVALID_PARAMETER;
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::SetMultiReminderDisclaimerUIConfig(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	ZNSDKError err = ZNSDKERR_SUCCESS;
	do
	{
		com::electron::sdk::proto::SetMultiReminderDisclaimerUIConfigParams proto_params;
		if (!SetProtoParam<com::electron::sdk::proto::SetMultiReminderDisclaimerUIConfigParams >(args, proto_params))
		{
			err = ZNSDKERR_INVALID_PARAMETER;
			break;
		}
		int _left = 0;
		if (proto_params.has_left())
		{
			_left = proto_params.left();
		}
		int _top = 0;
		if (proto_params.has_top())
		{
			_top = proto_params.top();
		}
		ZoomSTRING _parentWindowHandle;
		if (proto_params.has_parentwindowhandle())
		{
			_parentWindowHandle = s2zs(proto_params.parentwindowhandle());
		}
		unsigned long _backgroundColor = 0xffffff;
		if (proto_params.has_backgroundcolor())
		{
			_backgroundColor = proto_params.backgroundcolor();
		}
		err = _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().SetMultiReminderDisclaimerUIConfig(_left, _top, _parentWindowHandle, _backgroundColor);
	} while (false);

	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
void ZoomNodeMeetingReminderCtrlWrap::UpdateMultiReminderDisclaimerUI(const v8::FunctionCallbackInfo<v8::Value>& args)
{
	v8::Isolate* isolate = args.GetIsolate();
	ZNSDKError err = _g_native_wrap.GetMeetingServiceWrap().GetMeetingReminderCtrl().UpdateMultiReminderDisclaimerUI();
	v8::Local<v8::Integer> bret = v8::Integer::New(isolate, (int32_t)err);
	args.GetReturnValue().Set(bret);
}
//
//  ZMMainTabsDynamicTabsSink.h
//  zChatUI
//
//  Created on 2025/11/18.
//  Copyright © 2025 Zoom. All rights reserved.
//

#ifndef ZMMainTabsDynamicTabsSink_h
#define ZMMainTabsDynamicTabsSink_h

#import <Foundation/Foundation.h>
#import <PTUIBridge/IZMMainTabsDynamicHost.h>
#include "zPTApp/PTService/IPTAppWebService.h"
#include "cmmlib/CmmSettingTransfer.h"

#include <map>
#include <string>

class ZMMainTabsDynamicTabsSink : public zstref::ISettingTransferObserver {
public:
    explicit ZMMainTabsDynamicTabsSink(id<IZMMainTabsDynamicHost> host);
    ~ZMMainTabsDynamicTabsSink();
    
    void registerSink();
    void unregisterSink();
    
    void OnResponseDynamicTabs(const CmmInt64& returnCode, const zWebService_Biz::zGetDynamicTabsResponse& res);
    void OnDynamicTabIconReady(const Cmm::CAString& tabId, eDynamicTabIconKind kind, const Cmm::CString& localPath, CmmUInt32 result);
    void OnGetTokenList(const CmmInt64& returnCode, const std::map<Cmm::CAString, zWebService_Biz::TabTokenList>& tabIdTokens);
    
    virtual CmmBool InterestedIn(zstref::MessageType message) override;
    virtual void OnTransferSettingUpdated(zpref::zPolicyScene scene, CmmUInt32 message_type, const Cmm::CAString& key) override;
    
    void requestTokenList();
    // Covers a push received before lazy ChatUI loading.
    void requestDynamicTabs();
    
private:
    void updateDynamicTabs(const std::vector<zWebService_Biz::zDynamicTab>& tabs);
    void checkAndUpdateTabs();
    void applyFeatureToggleIfReady();
    
    IPTAppWebServiceSink_Wrapper<ZMMainTabsDynamicTabsSink> _webserviceSink;
    __unsafe_unretained id<IZMMainTabsDynamicHost> _host;
    
    bool _dynamicTabsReceived;
    bool _featureToggleReceived;
    bool _tokenListReceived;
    bool _unregistered;
};

#endif /* ZMMainTabsDynamicTabsSink_h */

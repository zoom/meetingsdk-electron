//
//  ZMMTWhiteboardWebView.h
//  zVideoUIEx
//
//  Created by Devl on 2022/11/28.
//  Copyright © 2022 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMMTWhiteboardWebBridgeDelegate <NSObject>
- (void)loadURL:(NSString *)URL;
- (void)postJSMessage:(NSString *)message;
- (void)refresh;

@optional
- (CmmBool)isCanvasShow;
@end

class ZMMTWhiteboardWebBridge : public ICmmWhiteboardWebview
{
public:
    ZMMTWhiteboardWebBridge(id<ZMMTWhiteboardWebBridgeDelegate> delegate);
    ~ZMMTWhiteboardWebBridge();
    
public:
    void RegisterSink(ICmmWhiteboardWebviewSink* p_sink) override;
    void UnRegisterSink(ICmmWhiteboardWebviewSink* p_sink) override;
    
    bool LoadUrl(const CString &url) override;
    void SetDocID(const CString& doc_id) override;
    void SetInstanceID(const CString& instance_id) override;
    void SetWebIsReady(CmmBool bReady) override;
    void PostJSMessageTo(const CString& js_message) override;
    
    CString GetUrl() override;
    CString GetDocID() override;
    CString GetInstanceID() override;
    CmmBool IsWebIsReady() override;
    CmmBool IsWebViewShow() override;
    void Refresh() override;

    void OnRecvJSMessage(const CString& js_message);
    void OnBinaryData(const CString& data_header, unsigned char* data, int data_len);
    void OnUrlLoadFinish(CmmBool bSuccess);

private:
    CString m_docID = "";
    CString m_url = "";
    CString m_instanceID = "";
    CmmBool m_isWebReady = CmmFalse;
    ICmmWhiteboardWebviewSink *m_sink = nil;
    __weak id<ZMMTWhiteboardWebBridgeDelegate> m_delegate;
};

NS_ASSUME_NONNULL_END

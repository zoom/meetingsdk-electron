//
//  ZMSurveysMgr.h
//  ChatUI
//
//  Created by Kay Fu on 2023/10/7.
//  Copyright © 2023 Zoom. All rights reserved.
//

#import <PTUIBridge/ZMViewMgr.h>
#import <zChatComponent/ZMWebViewContainerView.h>
#import <zUnifyWebViewApp/ZMUnifyWebViewDefine.h>
#import <zUnifyWebViewApp/ZMUnifyWebViewProtocol.h>
#import <PTUIBridge/IZMSurveysTab.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMSurveysMgr : ZMTabItemMgr <ZMWebViewContainerViewDelegate, IZMSurveysTab>

@end

NS_ASSUME_NONNULL_END

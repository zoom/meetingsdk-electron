//
//  ZMRecordPermissionReq.h
//  SaasBeeConfUIModule
//

#import <Foundation/Foundation.h>

@class ZMUser;

@interface ZMRecordPermissionReq : NSObject
@property (copy) NSString *reqId;
@property (copy) ZMUser *sender;
@end

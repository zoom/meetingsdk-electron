//
//  ZMMediaStreamServer.h
//  VideoUI
//
//  Created by Javenlee.Li on 2024/6/5.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@class ZMMediaStreamServer;
@class ZMMediaStreamServerApp;
@protocol ZMMediaServerDataSourceDelegate <NSObject>
@optional
- (void)addServer:(ZMMediaStreamServer *)server;
- (void)removeServer:(ZMMediaStreamServer *)server;
- (void)updateServer:(ZMMediaStreamServer *)server;
- (void)reloadServer:(ZMMediaStreamServer *)server;
@end

/**
    server : {  app1, app2...}
    server.tabID      = app.tabID
 */

@interface ZMMediaStreamServerApp : NSObject
@property (nonatomic, assign) NSInteger appStatus;
@property (nonatomic, strong) NSString* appStatusValue;
@property (nonatomic, strong) NSString* statusColorValue;
@property (nonatomic, strong) NSString* tabID;//serverID
@property (nonatomic, strong) NSString* appID;
@property (nonatomic, strong) NSString* appName;
@property (nonatomic, strong) NSString* iconURL;
@property (nonatomic, strong) NSString* linkText;
@property (nonatomic, strong) NSString* linkURL;
@property (nonatomic, strong) NSMutableArray<NSString*>* functions;
- (instancetype)initWithAppItem:(CmmIndicatorAppItem)app;
@end

@interface ZMMediaStreamServer : NSObject
@property (nonatomic, copy) NSString *tabID;//serverID
@property (nonatomic, copy) NSString *serverName;
@property (nonatomic, strong) NSString *serverIconURL;
@property (nonatomic, strong) NSString *serverDesc;
@property (nonatomic, strong) NSString *serverTooltip;
@property (nonatomic, strong) NSMutableArray<ZMMediaStreamServerApp*>* serverApps;
@property (nonatomic, assign, readonly) BOOL isActiveAppInServer;
//server
- (instancetype)initWithInfo:(CmmIndicatorInfo)info;
- (BOOL)serverUpdate;
//app
- (void)removeAppItemWithID:(NSString *)appID;
- (ZMMediaStreamServerApp *)appWithAppID:(NSString *)appID;
@end

@interface NSArray (ZMMediaStreamServerApp)
- (BOOL)containApp:(ZMMediaStreamServerApp *)app;
- (NSUInteger)indexOfApp:(ZMMediaStreamServerApp *)app;
@end
@interface NSMutableArray (ZMMediaStreamServerApp)
- (BOOL)addApp:(ZMMediaStreamServerApp *)app;
- (BOOL)insertApp:(ZMMediaStreamServerApp *)app atIndex:(NSUInteger)index;
- (BOOL)removeApp:(ZMMediaStreamServerApp *)app;
@end
@interface NSArray (ZMMediaStreamServer)
- (BOOL)containServer:(ZMMediaStreamServer *)server;
- (NSUInteger)indexOfServer:(ZMMediaStreamServer *)server;
@end
@interface NSMutableArray (ZMMediaStreamServer)
- (BOOL)addServer:(ZMMediaStreamServer *)server;
- (BOOL)insertServer:(ZMMediaStreamServer *)server atIndex:(NSUInteger)index;
- (BOOL)removeServer:(ZMMediaStreamServer *)server;
@end

NS_ASSUME_NONNULL_END

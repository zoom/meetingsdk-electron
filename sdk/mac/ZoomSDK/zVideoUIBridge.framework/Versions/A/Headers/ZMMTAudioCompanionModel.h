//
//  ZMMTAudioCompanionModel.h
//  VideoUI
//
//  Created by Walt.Li on 2024/9/2.
//  Copyright © 2024 zoom.us. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMMTAudioCompanionModel : NSObject

@property (nonatomic, strong) NSString *name;
@property (nonatomic, strong) NSString *identifier;
@property (nonatomic, assign) BOOL selected;


+ (instancetype)modelWithName:(NSString *)name 
                   identifier:(NSString *)identifier
                     selected:(BOOL)selected;
@end

NS_ASSUME_NONNULL_END

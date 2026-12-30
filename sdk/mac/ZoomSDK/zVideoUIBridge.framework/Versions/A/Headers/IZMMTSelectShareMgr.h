//
//  IZMMTSelectShareMgr.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>
#import <Prism/ZMRoutableObject.h>

@class ZPShareSelectWindowModel;

NS_ASSUME_NONNULL_BEGIN

/**
 * @router ZMMTShared
 */
@protocol IZMMTSelectShareMgr <ZMRoutableObject>

- (BOOL)shouldShowSelections:(int)inType;
- (void)prepareScreenShareWithModel:(ZPShareSelectWindowModel *)model;
- (void)prepareScreenShareWithModels:(NSArray<ZPShareSelectWindowModel *> *)models;
- (void)startVideoShareWithPath:(NSString *)filePath;

@end

NS_ASSUME_NONNULL_END

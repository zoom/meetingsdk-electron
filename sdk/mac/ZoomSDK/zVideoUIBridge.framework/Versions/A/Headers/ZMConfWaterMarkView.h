//
//  ZMConfWaterMarkView.h
//  WaterMarkDemo
//
//  Created by martin.yu on 6/23/21.
//

#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, ZMConfWaterMarkStyle) {
    ZMConfWaterMarkStyleSingle,
    ZMConfWaterMarkStyleMultiple,
    ZMConfWaterMarkStyleAuto, // Auto select single or multiple style according to view‘s size
};

@interface ZMConfWaterMarkView : NSView
@property (nonatomic, copy, nullable) NSString *text;
@property (nonatomic, assign) CGFloat textOpacityLevel;
/// This value will be used when waterMarkStyle == ZMConfWaterMarkStyleSingle && singlePostion != ZMConfWaterMarkSinglePostionMiddle
@property (nonatomic, assign) NSEdgeInsets contentInsets;
@property (nonatomic, assign) NSEdgeInsets renderInsets;
@property (nonatomic, assign) ZMConfWaterMarkStyle waterMarkStyle;
@property (nonatomic, assign) ZMConfWaterMarkPosition waterMarkPostion;
@end

NS_ASSUME_NONNULL_END

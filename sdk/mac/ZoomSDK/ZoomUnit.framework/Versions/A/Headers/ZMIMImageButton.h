//
//  ZMIMImageButton.h
//  ZoomUnit
//
//  Created by Cooper.Chen on 2026/10/10.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface ZMIMImageButton : PZMRichKeyButton
{
    BOOL                            _entered;
    NSTrackingArea*                 _area;
    NSImage*                        _hoverImage;
    BOOL                            _hasBack;
    BOOL                            _shouldShowTitle;
    NSColor*                        _hoverTitleColor;
    NSColor*                        _defaultTitleColor;
}

@property(nonatomic, readwrite, retain) NSImage* hoverImage;
@property (nonatomic, readwrite, assign) BOOL hasBack;
@property (nonatomic, readwrite, assign) BOOL entered;
@property (nonatomic, readwrite, assign) BOOL shouldShowTitle;
@property (nonatomic, readwrite, copy) NSColor* hoverTitleColor;
@property (nonatomic, readwrite, copy) NSColor* defaultTitleColor;

@end

NS_ASSUME_NONNULL_END

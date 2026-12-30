//
//  ZMBackgroundView.h
//  ZCommonUI
//
//  Created by John on 3/11/14.
//  Copyright (c) 2014 zoom. All rights reserved.
//

#import <Cocoa/Cocoa.h>

//backgroud view with title in central or left
//ZOOM-5960
@interface ZMBOWarningView : NSView <NSAccessibilityStaticText>//ZOOM-38370
{
    NSString*           _title;
    NSColor*            _titleColor;
    NSFont*             _font;
    NSColor*            _backgroundColor;
    NSColor*            _underLineColor;
    BOOL                _isUpsideDown;
    BOOL                _drawTitleLeftSide;//ZOOM-4998
    BOOL                _disableAccessibility;//ZOOM-34295
    float               _titleLeftSideOffset;
    NSString*           _zmAccessibilityTitle; //ZOOM-38587
    float               _cornerRadius;//ZOOM-86158
    NSColor*            _borderColor;//ZOOM-86158
}
@property (nonatomic, readwrite, retain)NSString*           zmAccessibilityTitle; //ZOOM-38587
@property (nonatomic, readwrite, retain)NSString*           title;
@property (nonatomic, readwrite, retain)NSColor*            titleColor;
@property (nonatomic, readwrite, retain)NSFont*             font;
@property (nonatomic, readwrite, retain)NSColor*            backgroundColor;
@property (nonatomic, readwrite, retain)NSColor*            underLineColor;
@property (nonatomic, readwrite, assign)BOOL                isUpsideDown;
@property (nonatomic, readwrite, assign)BOOL                drawTitleLeftSide;//ZOOM-4998
@property (nonatomic, readwrite, assign)BOOL                disableAccessibility;//ZOOM-34295
@property (nonatomic, readwrite, assign)float               titleLeftSideOffset;//ZOOM-5960
@property (nonatomic, readwrite, retain)NSColor*            borderColor;//ZOOM-86158
@property (nonatomic, readwrite, assign)float               cornerRadius;//ZOOM-86158

- (void)sizeToFit;//limited width
- (int)preferedWidth;//draw title one line
@end

@interface ZMMovingWindowInfoView : ZMBOWarningView
{
    NSPoint     _startPoint;
    NSRect      _startRect;//ZOOM-37939
}
@end

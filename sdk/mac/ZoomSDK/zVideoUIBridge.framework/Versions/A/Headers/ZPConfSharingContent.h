//
//  ZPConfSharingContent.h
//  SaasBeeConfUIModule
//
//  Created by Justin on 4/10/12.
//  Copyright (c) 2012 Zipow. All rights reserved.
//

#import <Cocoa/Cocoa.h>

APPKIT_EXTERN NSString* const kZoomRemoteControlNotification;
APPKIT_EXTERN NSString* const kZoomRemoteControlEventType;

@class ZMInputMethodWindow;

@protocol ZMConfSharingContentDelegate <NSObject>

- (void)onContentViewDidBecomeFirstResponder;
- (void)onContentViewDidResignFirstResponder;
- (BOOL)onContentViewShouldPassThroughMouseDownEvent;
- (void)onContentViewHandleMouseUpEvent:(NSEvent *)theEvent;
- (BOOL)onContentViewShouldPassThroughKeyDownEvent;
- (BOOL)onContentViewShouldPassThroughKeyUpEvent;
- (BOOL)onContentViewShouldPassThroughScrollWheelEvent;
- (void)onContentViewSendRCEvent:(NSEvent *)event;

@end

@interface ZPConfSharingContent : NSView<NSTextInputClient>
{
//    ZPConfSharingMainViewController* _shareMgr;
    
    // begin -- add by brown for CJK support in Remote Control
    NSTimeInterval _timeStamp;
    NSInteger _windowNum;
    NSGraphicsContext* _context;
    NSArray* _keyLayout;
    int _keycode;
    BOOL _bMarked;
    BOOL _repeatkey;
    BOOL _useTextInput;
    
    ZMInputMethodWindow* _inputMethod;
    // end
}
@property (weak) id<ZMConfSharingContentDelegate> viewDelegate;
- (void)cleanUp;
- (BOOL)checkKeyboradLayout;
- (void)addKeyboardNotification:(NSNotificationName)name;
- (void)removeKeyboardNotification:(NSNotificationName)name;

@end

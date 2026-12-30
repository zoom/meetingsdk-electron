//
//  ZMHyperLinkTextField.h
//  hyperLinkTest
//
//  Created by likevin on 16/3/10.
//  Copyright © 2016 zoom.us. All rights reserved.
//

#import <Cocoa/Cocoa.h>

//HyperlinkTextView support accessibility
//Can only added or remove all of them and re-add
//If the TextView change it's frame or scroll need call relayoutUrlButton outside
//ZOOM-40537{
@interface ZMHyperLinkButton: NSButton
{
    NSString*       _urlString;
    NSRange         _urlRange;
}
@property(nonatomic, assign) NSRange urlRange;

- (void)setHyperLinkString:(NSString*)urlString range:(NSRange)range;
@end

@interface ZMHyperLinkTextView : NSTextView
{
    NSMutableArray*        _urlButtonArray;
}

- (void)cleanupUrlButton;
- (void)relayoutUrlButton;
- (void)addUrlbyRange:(NSString*)usrString range:(NSRange)range;
@end
//ZOOM-40537}

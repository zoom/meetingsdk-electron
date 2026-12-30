//
//  ZMInfoMenuView.h
//  VideoUI
//
//  Created by Javenlee Li on 2023/9/5.
//  Copyright © 2023 zoom.us. All rights reserved.
//


NS_ASSUME_NONNULL_BEGIN

@interface ZMInfoMenuView : ZMHMenuItemView

@property (nonatomic, assign) BOOL enable;
@property (nonatomic, assign) BOOL checked;
@property (nonatomic, strong) NSImageView *titleImageView;

@property (nonatomic, strong) ZMLabel *titleLabel;
@property (nonatomic, strong) NSString *titleString;
@property (nonatomic, strong) NSColor *titleStringColor;
@property (nonatomic, strong) NSColor *titleStringHoverColor;
@property (nonatomic, strong) NSAttributedString *titleAttributedString;
@property (nonatomic, strong) NSAttributedString *titleHoverAttributedString;

@property (nonatomic, strong) ZMLabel *descriptionLabel;
@property (nonatomic, strong) NSString *descriptionString;
@property (nonatomic, strong) NSColor *descriptionStringColor;
@property (nonatomic, strong) NSColor *descriptionStringHoverColor;
@property (nonatomic, strong) NSAttributedString *descriptionAttributedString;
@property (nonatomic, strong) NSAttributedString *descriptionHoverAttributedString;

@property (nonatomic, strong) ZMLabel *trailingLabel;
@property (nonatomic, strong) NSString *trailingString;
@property (nonatomic, strong) NSColor *trailingStringColor;
@property (nonatomic, strong) NSColor *trailingStringHoverColor;
@property (nonatomic, strong) NSAttributedString *trailingAttributedString;
@property (nonatomic, strong) NSAttributedString *trailingHoverAttributedString;

@property (nonatomic, strong) ZMHelpButton *infoButton;
@property (nonatomic, strong) NSAttributedString *infoAttributedString;

@property (nonatomic, strong) NSColor *itemViewBackgroundColor;      /**clear color*/
@property (nonatomic, strong) NSColor *itemViewHoverBackgroundColor; /**subtleNeutralHovered*/

@property (nonatomic, assign) NSEdgeInsets margin;              /**{6, 24, 6, 18}*/
@property (nonatomic, assign) CGFloat verticalIndentation;      /**0*/
@property (nonatomic, assign) CGFloat horizontalIndentation;    /**8*/

- (void)relayoutFrameUI; /**< !!! Required !!! */

@end

NS_ASSUME_NONNULL_END

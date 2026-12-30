//
//  IZMThemeMgr.h
//  ZoomSetting
//
//  Created by Francis Zhuo on 2024/2/4.
//

#import <Foundation/Foundation.h>
#import <ZoomUnit/zoom_client_conf.h>
#import <Prism/Prism.h>
#import <ZoomUnit/ZPBundleHelper.h>
#import <ZoomUnit/ZMProductBuildMgr.h>
#import <ZoomUnit/ZMAppProtocol.h>
#import <ZoomUnit/ZMPkgAuthHelper.h>
#import <ZoomUnit/ZMMessagePort.h>
#import <ZoomUnit/ZPLogHelper.h>
#import <ZoomUnit/NSView+ZoomUnit.h>
#import <ZoomUnit/NSBundle+ZoomUnit.h>
#import <Prism/Prism-Swift.h>

NS_ASSUME_NONNULL_BEGIN

@protocol ZMThemeObject <NSObject>
@property(assign) ZMThemeName name;
@property(strong) NSColor* color;
@property(strong) NSImage* image;
@property(strong) NSImage* selectedImage;
@property(strong) NSString* nameString;
@end

@protocol IZMThemeMgr <NSObject>
- (ZMThemeName)selectedThemeName;
- (ZMThemeName)selectedThemeName:(BOOL*)manual;
- (NSString*)selectedThemeStringName;
- (void)selectThemeWithName:(ZMThemeName)name;
- (void)setNeedsDisplay:(BOOL)needs;

- (NSArray<id<ZMThemeObject>>*)themeArray;

- (void)applyUserAppearance:(ZMUserAppearance)appearance;
@end

@protocol ZMThemeProtocol <NSObject>
- (void)themeDidChanged;
@end

NS_ASSUME_NONNULL_END

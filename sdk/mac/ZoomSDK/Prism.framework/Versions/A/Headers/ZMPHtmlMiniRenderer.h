/*****************************************************************************
 *
 * Copyright (C) 2025, Zoom Video Communications, Inc
 * ZMPHtmlMiniRenderer.h
 *
 * Minimal HTML-to-NSAttributedString renderer for zUI Text(.html(true)) labels
 * on macOS.
 *
 * Replaces [NSAttributedString initWithHTML:options:documentAttributes:] which
 * is WebKit-backed (main-thread only, slow first call, default font/color not
 * controllable, and forces the caller to reverse-engineer the original HTML
 * structure to recover <em>/<li>/etc. ranges).
 *
 * Supported HTML subset (matches what actually arrives on macOS today):
 *   - block:   <p>, <br>, <br/>, <br />
 *   - inline:  <b>, <strong>, <i>, <em>, <u>
 *   - font:    <font color="#RGB"> / <font color="#RRGGBB"> /
 *              <font color="#AARRGGBB">
 *   - link:    <a href="..." [target=...] [rel=...]>
 *   - list:    <ol>, <ul>, <li>  (with nesting; <li> may contain <p> and
 *              inline emphasis tags)
 *   - entities: &amp; &lt; &gt; &quot; &apos; &nbsp; &#NN; &#xHH;
 *
 * Unknown tags are treated transparently: the tag itself is skipped and the
 * inner content is rendered normally (matches WebKit's lenient behavior).
 *
 * List layout values are supplied by the caller:
 *   - list indent per level
 *   - list paragraph spacing
 *   - standalone paragraph spacing
 *   - ordered marker by level%3: "N. " / "a. " / "I. "
 *   - unordered marker by level%3: "\u2022 " / "\u25E6 " / "\u25AA "
 *   - HTML default black text is mapped to defaultColor
 *   - <font color> accepts only strict #RGB / #RRGGBB / #AARRGGBB values
 *   - bold text is mapped to boldColor (unless an explicit color was set)
 *****************************************************************************/
#ifndef ZMP_HTML_MINI_RENDERER_H
#define ZMP_HTML_MINI_RENDERER_H

#ifdef __OBJC__

#import <AppKit/AppKit.h>
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Renders the supported HTML subset into an NSAttributedString.
///
/// @param html          The raw HTML string. May contain plain text and the
///                      supported tags / entities listed in the file header.
///                      Pass nil or empty to receive an empty attributed string.
/// @param defaultFont   Font applied to text that has no explicit override.
///                      Bold / italic variants are derived from this via
///                      NSFontManager (family + size are preserved).
/// @param defaultColor  Foreground color for body text. Used in place of the
///                      HTML default black so the result is theme-aware.
/// @param boldColor     Foreground color for bold runs that don't have an
///                      explicit color from the source HTML. Pass nil to keep
///                      bold runs at defaultColor.
/// @param listIndentPerLevel
///                      Indent added for each list nesting level. Must be a
///                      finite, non-negative value; invalid values use zero.
/// @param listParagraphSpacing
///                      Paragraph spacing for list items. Must be finite and
///                      non-negative; invalid values use zero.
/// @param textParagraphSpacing
///                      Paragraph spacing for standalone <p> and <div>
///                      blocks. Must be finite and non-negative; invalid
///                      values use zero.
#ifdef __cplusplus
extern "C" {
#endif

/// Resolves non-hex values from a <font color="..."> attribute, such as a
/// theme token. Return nil for values the caller does not recognize.
///
/// @warning The value originates from the HTML input and must be treated as
/// untrusted data. Do not evaluate it as code or use it to access files,
/// launch processes, or make network requests.
typedef NSColor* _Nullable (^ZMPHtmlColorResolver)(NSString* value);

/// Renders HTML using an optional caller-provided color-token resolver.
NSAttributedString* ZMPHtmlRenderToAttributedStringWithColorResolver(
                                                    NSString* _Nullable html,
                                                    NSFont* defaultFont,
                                                    NSColor* defaultColor,
                                                    NSColor* _Nullable boldColor,
                                                    ZMPHtmlColorResolver _Nullable colorResolver,
                                                    CGFloat listIndentPerLevel,
                                                    CGFloat listParagraphSpacing,
                                                    CGFloat textParagraphSpacing);

NSAttributedString* ZMPHtmlRenderToAttributedString(NSString* _Nullable html,
                                                    NSFont* defaultFont,
                                                    NSColor* defaultColor,
                                                    NSColor* _Nullable boldColor,
                                                    CGFloat listIndentPerLevel,
                                                    CGFloat listParagraphSpacing,
                                                    CGFloat textParagraphSpacing);

#ifdef __cplusplus
}
#endif

NS_ASSUME_NONNULL_END

#endif // __OBJC__

#endif // ZMP_HTML_MINI_RENDERER_H

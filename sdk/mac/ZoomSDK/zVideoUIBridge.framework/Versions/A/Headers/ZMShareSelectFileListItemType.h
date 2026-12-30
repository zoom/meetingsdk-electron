//
//  ZMShareSelectFileListItemType.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Flat doc-type enum: row icon + share flow.
/// Subtypes render with their own icon but route through a parent product for
/// share/create/copy behavior — collapse them with zmflProductRoot() below:
///   Canvas root  ← Summary, Agenda, Database
///   Paper  root  ← MSWord         (.docx imported into Paper)
///   Sheets root  ← MSExcel        (.xlsx imported into Spreadsheet)
///   Slides root  ← MSPowerpoint   (.pptx imported into Presentation)
typedef NS_ENUM(NSInteger, ZMShareSelectFileListItemType) {
    ZMShareSelectFileListItemTypeOther = 0,
    ZMShareSelectFileListItemTypeCanvas,
    ZMShareSelectFileListItemTypeSlides,
    ZMShareSelectFileListItemTypeSheets,
    ZMShareSelectFileListItemTypePaper,
    ZMShareSelectFileListItemTypeSummary,
    ZMShareSelectFileListItemTypeAgenda,
    ZMShareSelectFileListItemTypeDatabase,
    ZMShareSelectFileListItemTypeMSWord,
    ZMShareSelectFileListItemTypeMSExcel,
    ZMShareSelectFileListItemTypeMSPowerpoint,
    ZMShareSelectFileListItemTypeWhiteboard,
};

/// Subtype → product root: every behavior switch (share / create / copy / ZUI
/// dialog dispatch / bridge file-type) collapses subtypes via this helper so
/// the switch only needs to handle the 4 product roots (Canvas / Paper / Sheets / Slides).
/// Icon naming, in contrast, uses each subtype directly — do NOT call this in
/// icon-name code.
NS_INLINE ZMShareSelectFileListItemType zmflProductRoot(ZMShareSelectFileListItemType t) {
    switch (t) {
        case ZMShareSelectFileListItemTypeSummary:
        case ZMShareSelectFileListItemTypeAgenda:
        case ZMShareSelectFileListItemTypeDatabase:
            return ZMShareSelectFileListItemTypeCanvas;
        case ZMShareSelectFileListItemTypeMSWord:
            return ZMShareSelectFileListItemTypePaper;
        case ZMShareSelectFileListItemTypeMSExcel:
            return ZMShareSelectFileListItemTypeSheets;
        case ZMShareSelectFileListItemTypeMSPowerpoint:
            return ZMShareSelectFileListItemTypeSlides;
        default:
            return t;
    }
}

NS_ASSUME_NONNULL_END

//
//  ZMDocImportTypes.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, ZMDocImportStartResult) {
    ZMDocImportStartResultStarted = 0,
    ZMDocImportStartResultInvalidPath,
    ZMDocImportStartResultCannotReadFile,
    ZMDocImportStartResultInvalidFileName,
    ZMDocImportStartResultUnsupportedExtension,
    ZMDocImportStartResultFileTooLarge,
    ZMDocImportStartResultOtherFailure,
    ZMDocImportStartResultOperationLimitReached,
};

typedef NS_ENUM(NSInteger, ZMDocImportState) {
    ZMDocImportStateValidating = 0,
    ZMDocImportStateQueued,
    ZMDocImportStateRequestingUploadUrl,
    ZMDocImportStateReadyToUpload,
    ZMDocImportStateUploading,
    ZMDocImportStateCompletingMultipart,
    ZMDocImportStateAwaitingUserConfig,
    ZMDocImportStateCreatingImport,
    ZMDocImportStatePollingImport,
    ZMDocImportStateSucceeded,
    ZMDocImportStateFailed,
    ZMDocImportStateCanceled,
};

NS_ASSUME_NONNULL_END

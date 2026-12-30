//
//  NSString+ZoomUnit.h
//  ZoomUnit
//
//  Created by Cooper.Chen on 2025/6/11.
//

#import <Foundation/Foundation.h>

#ifdef __cplusplus
namespace Cmm {
template <class T> class CStringT;
typedef CStringT<char> CAString;
}
#endif


NS_ASSUME_NONNULL_BEGIN

@interface NSString (ZoomUnit)

@property (readonly) BOOL isSvgImageExist;

#ifdef __cplusplus
+ (NSString *)stringWithCAString:(const Cmm::CAString&)caString;
#endif


@end

@interface NSString (URLQueryParameter)

/// Returns a URL string with the specified query parameter added.
/// When `overwriteExisting` is `YES`, existing query items with the same key are replaced;
/// when it is `NO`, the pair is added only if the key does not already exist.
/// Returns `nil` if the key or value is not a string, the key is empty, or `self` is not a valid absolute URL;
/// `error` describes the reason.
/// Sets `error` to `nil` on success.
- (nullable NSString *)URLStringByAddingQueryKey:(NSString *)key
                                           value:(NSString *)value
                               overwriteExisting:(BOOL)overwriteExisting
                                           error:(NSError * _Nullable * _Nullable)error;

/// Returns a URL string with the query parameters from the dictionaries added.
/// Each dictionary maps query keys to values; keys within each dictionary are processed in sorted order.
/// When `overwriteExisting` is `YES`, existing items with matching keys are replaced; when it is `NO`,
/// items whose keys already exist are skipped. If a key appears in multiple dictionaries, later values
/// replace earlier ones when `overwriteExisting` is `YES`; otherwise, the first value is kept. Passing
/// `nil` is equivalent to an empty array and returns an unchanged copy of `self`.
/// Returns `nil` for empty keys, invalid entry types, or an invalid URL; `error` describes the reason.
- (nullable NSString *)URLStringByAddingQueryParameters:(nullable NSArray<NSDictionary<NSString *, NSString *> *> *)queryParameters
                                     overwriteExisting:(BOOL)overwriteExisting
                                                 error:(NSError * _Nullable * _Nullable)error;

/// Returns a URL string with the specified query parameter removed.
/// If `value` is `nil` or empty, all query items with the specified key are removed;
/// otherwise, only items matching both the key and value are removed.
/// Returns `nil` if `self` is not a valid absolute URL and sets `error` to the validation reason.
/// Sets `error` to `nil` when `self` is valid.
- (nullable NSString *)URLStringByRemovingQueryKey:(NSString *)key
                                             value:(nullable NSString *)value
                                             error:(NSError * _Nullable * _Nullable)error;

/// Returns a query string with the specified parameter removed. The receiver must be a raw query
/// string without a leading "?"; an empty string is valid. Key/value text is compared literally,
/// without percent decoding. If `value` is `nil` or empty, all items with the specified key are
/// removed; otherwise, only items matching both key and value are removed. Returns `nil` if the
/// wrapped URL cannot be parsed.
- (nullable NSString *)queryStringByRemovingKey:(NSString *)key
                                          value:(nullable NSString *)value;


/// Returns the receiver with a query key-value pair added. The receiver is treated as a raw query
/// string; an empty string is supported. Existing keys are replaced when `overwriteExisting` is
/// `YES`; when it is `NO`, the pair is added only if the key does not already exist.
- (nullable NSString *)queryStringByAddingQueryKey:(NSString *)key
                                             value:(NSString *)value
                                 overwriteExisting:(BOOL)overwriteExisting;

@end

NS_ASSUME_NONNULL_END

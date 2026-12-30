//
//  ZMShareSelectFileListImportedItem.h
//  VideoUIBridge
//

#import <Foundation/Foundation.h>
#import "IZMShareSelectFileListItem.h"

NS_ASSUME_NONNULL_BEGIN

/// Share-dialog item for a file that was just imported and is not yet in the recent list.
/// Owner is the current user, with Edit as the max level and persistent access enabled.
@interface ZMShareSelectFileListImportedItem : NSObject <IZMShareSelectFileListItem>

@property (nonatomic, readonly, assign) ZMShareSelectFileListItemType type;
@property (nonatomic, readonly, copy) NSString *displayName;
@property (nonatomic, readonly, copy) NSString *ownerName;
@property (nonatomic, readonly, copy) NSString *docId;
@property (nonatomic, readonly, assign) BOOL enabled;
@property (nonatomic, readonly, assign) ZMMTDocParticipantAccess participantPermission;
@property (nonatomic, readonly, assign) BOOL canEditPermission;
@property (nonatomic, readonly, assign) BOOL canCommentPermission;
@property (nonatomic, readonly, assign) BOOL persistentSharePermission;

- (instancetype)initWithType:(ZMShareSelectFileListItemType)type
                 displayName:(NSString *)displayName
                   ownerName:(NSString *)ownerName
                       docId:(NSString *)docId NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

NS_ASSUME_NONNULL_END

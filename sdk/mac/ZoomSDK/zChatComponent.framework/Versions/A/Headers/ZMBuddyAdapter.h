//
//  ZMBuddyAdapter.h
//  Zoom
//
//  Created by Deal Shao on 9/25/13.
//  Copyright (c) 2013 Zoom Video Communications, Inc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <zChatBase/ZMIMCommonDefine.h>
#import <zChatBase/ZMBuddyAdapterTypes.h>
#import <zChatBase/ZMBuddyBaseProtocol.h>
#if defined(__cplusplus)
#include <cmmlib/CmmString.h>
#import <zPTApp/SaasBeePTAppInterface.h>
#endif

NS_ASSUME_NONNULL_BEGIN

@class ZMRoomCalloutDevice;
@class ZMUserSignatureData;

@interface ZMMTBuddyModel : NSObject

@property (nonatomic, assign) BOOL isApp;
@property (nonatomic, assign) BOOL isInMeeting;
@property (nonatomic, copy, nullable) NSString *userGuid;
@property (nonatomic, copy, nonnull) NSString *userJid;
@property (nonatomic, copy) NSString *displayName;
@property (nonatomic, assign) NSInteger joinIndex;

@property (nonatomic, copy, nullable) NSString *email;
@property (nonatomic, copy, nullable) NSString *picUrl;
@property (nonatomic, copy, nullable) NSString *picPath;

#if defined(__cplusplus)
+ (nullable ZMMTBuddyModel *)modelWithBuddy:(const NS_ZOOM_MESSAGER::MeetBuddyInfo &)buddy;
+ (nullable ZMMTBuddyModel *)modelWithUserInfo:(const NS_ZOOM_MESSAGER::MeetInviteeUserInfo &)userInfo;
+ (nullable ZMMTBuddyModel *)modelWithAppInfo:(const NS_ZOOM_MESSAGER::MeetAppInfo &)appInfo;
#endif
- (BOOL)isConfirmToSearchKey:(NSString*)searchKey;

@end

@interface ZMBuddyAdapter : NSObject<ZMBuddyBaseProtocol>

@property (nonatomic, copy) NSString* m_jID;
@property (nonatomic, copy) NSString* m_buddyID; //ZOOM-421897
@property (nonatomic, copy) NSString* m_accountID; 
@property (nonatomic, copy) NSString* m_phoneNumber;
@property (nonatomic, copy) NSString* m_screenName;
@property (nonatomic, copy) NSString* m_pronoun;
@property (nonatomic, copy) NSString* m_firstName;
@property (nonatomic, copy) NSString* m_lastName;
@property (nonatomic, copy) NSString* m_email;
@property (nonatomic, copy) NSString* m_department;
@property (nonatomic, copy) NSString* m_jobTitle;
@property (nonatomic, copy) NSString* m_timezoneId;
@property (nonatomic, copy) NSString* m_location;
@property (nonatomic, copy) NSString* m_companyName;
@property (nonatomic, copy) NSString* m_mobile;
@property (nonatomic, copy, nullable) NSString* m_localPicturePath;
@property (nonatomic, copy, nullable) NSString* m_localBigPicturePath;
@property (nonatomic, copy, nullable) NSString* m_pictureURL;
@property (nonatomic, copy) NSString* m_managerName;
@property (nonatomic, copy) NSString* m_managerjID;
@property (nonatomic, copy) NSString* customMessage;
@property (nonatomic, copy) NSString* vanityUrl;
@property (nonatomic, copy) NSString* countryCode;
@property (nonatomic, copy) NSString* noCountryCodePhoneNumber;
@property (nonatomic, copy) NSString* sipPhoneNumber;
@property (nonatomic, strong, nullable) NSArray *m_additionalPhoneNumbers;
@property (nonatomic, assign) BOOL m_hasAdditionalPhoneNumbers;
@property (nonatomic, strong) NSArray *m_additionalCompletePhoneNumbers; //profile number with countryCode
@property (nonatomic, strong) NSMutableArray *m_additionalCompletePhoneNumbersWithoutLabel; //profile number with countryCode,do not have label
@property (nonatomic, assign) BOOL m_isPictureDownloaded;
/// You sent a contact request to the user, and your request haven't accepted yet. This pendding is global
@property (nonatomic, assign) BOOL isPending;
/// the user can be anyone(evan your contact or not). the user was invited to join this channel from you,  but hasn't joined yet. So. the user is now pending in this channel and should show in the channel's memberList
@property (nonatomic, copy) NSString *pendingUserID;
@property (nonatomic, assign) BOOL isAvailable;
@property (nonatomic, assign) BOOL isNonFriend;
@property (nonatomic, assign) NSInteger  imPresence;
#if defined(__cplusplus)
@property (nonatomic, assign) ZoomIMPresenceStatus  imPresenceStatus;
#endif
@property (nonatomic, assign) BOOL isMobileOnline;
@property (nonatomic, assign) BOOL isDesktopOnline;
@property (nonatomic, assign) BOOL isBuddy;
@property (nonatomic, assign) BOOL isSupportE2E;
@property (nonatomic, assign) BOOL isZoomRoom;
@property (nonatomic, assign) BOOL isRobot;
@property (nonatomic, assign) BOOL isDeactivated;
@property (nonatomic, assign) BOOL isTerminated;
@property (nonatomic, assign) BOOL isBlocked;
@property (nonatomic, assign) BOOL isRoomDevice;
@property (nonatomic, assign) BOOL isSharedGlobalUser;
@property (nonatomic, assign) BOOL isPersonalContact;
@property (nonatomic, assign) BOOL isZoomPhoneAppliances;
@property (nonatomic, assign) BOOL isAddToVipGroup;
@property (nonatomic, assign) BOOL isZPEntities;
@property (nonatomic, assign, readonly) BOOL isAuditRobot;
@property (nonatomic, assign, readonly) BOOL isSystemApp;
@property (nonatomic, assign) BOOL IsMeetingGuest;// meeting guest user
@property (nonatomic, strong) ZMRoomCalloutDevice *roomDeviceInfo;
@property (nonatomic, copy) NSString *robotCmdPrefix;
@property (nonatomic, copy) NSString *statusString;
@property (nonatomic, copy) NSString *introductionString;
@property (strong) NSMutableArray* directNumbers;
@property (strong) NSMutableArray* cloudPhoneNumbers;
@property (strong) NSMutableArray* cloudCustomsNumbers;
@property (copy, nullable) NSString*  extension;
@property (copy, nullable) NSString*  companyNumber;
@property (nonatomic, assign) BOOL isSameAccountContact;// same company & same site
@property (nonatomic, assign) BOOL isNotSameAccountContact;
@property (nonatomic, assign) BOOL isSameOrgContact;// same company & maybe not same site
@property (assign) BOOL isPresenceSynced;
@property (assign) BOOL canChat;
@property (assign) ZMIMBuddyPresenceType presenceType;
@property (copy) NSDate* lastMessageTime;
@property (nonatomic,readonly) NSInteger lastUpdateState;
@property (assign) NSInteger lastMatchScore;

@property (assign, readonly) BOOL isAvailableAlert;//ZOOM-65418

@property (nonatomic,copy) NSString *profilePhoneNumber;
@property (nonatomic,copy) NSString *profileCountryCode;
#if defined(__cplusplus)
@property (nonatomic,assign) ssb_xmpp::ZoomBuddyGroupBuddyType buddyType;
#endif
@property (nonatomic, readonly) BOOL isAADContact;

@property (nonatomic,assign) BOOL isIMBlockedByIB;
@property (nonatomic,assign) BOOL isMeetingBlockedByIB;
@property (nonatomic,assign) BOOL isPhoneCallBlockedByIB;
@property (nonatomic,assign) BOOL isSMSBlockedByIB;
@property (nonatomic,assign) BOOL isDisableChatAndMeeting;

@property (nonatomic,assign) BOOL isReallyExternalContact;// if other side is in same org, return YES, otherwise return NO (this property only for user, not include ZoomRoom and ZoomDevice)
@property (nonatomic,assign) BOOL isContactCanChat;// if other side is your friend who belongs to different org Or is in same org, return YES, otherwise return NO (this property only for user, not include ZoomRoom and ZoomDevice)
@property (nonatomic,assign) BOOL isNotRealBuddy;
@property (nonatomic,assign) BOOL isShowInClientDirectory;

@property (nonatomic, readonly) BOOL canRobotAcceptFiles;

@property (nonatomic, nullable, readonly) ZMUserSignatureData *signatureData;
@property (nonatomic, nullable, readonly) NSString *signatureContent;
@property (nonatomic, nullable, readonly) NSAttributedString *calculatedSignatureContent;
@property (nonatomic, readonly) BOOL isEnableSignatureReminder;
@property (nonatomic, readonly) BOOL isSignatureOutOfDate;
@property (nonatomic, readonly) BOOL isSignatureAsClosedReminder;// if the customer has closed signature reminder for this buddy(include myself)

@property (nonatomic, assign) NSInteger resourceType; //[ZOOM-288416] Check whether desktop or mobile login

@property (nonatomic, copy) NSString *phoneNumberType;
#if defined(__cplusplus)
@property (nonatomic, assign) zoom_sipcall_app::CmmSIPPhoneNumberType matchedNumberType;
#endif
@property (nonatomic, assign) BOOL isFromPAB;

@property (nonatomic, readonly) BOOL isMyBot;

@property (nonatomic, readonly) ZMWorkLocation workLocation;

@property (nonatomic, copy) NSString *sessionId;

@property (nonatomic, strong, nullable) NSArray *emails;

+ (instancetype)myself;

- (BOOL)isMyself;
#if defined(__cplusplus)
- (id)initWithZoomBuddy:(NS_ZOOM_MESSAGER::IZoomBuddy*)buddy;
- (void)updateWithBuddy:(NS_ZOOM_MESSAGER::IZoomBuddy*)buddy;
#endif
- (BOOL)isConformToSearchKey:(NSString*)searchKey;
- (void)update;
- (BOOL)updatePrensence;
- (void)updateInformationBarrier;
- (void)cleanLastUpdateState;
- (void)refreshVCard:(BOOL)bRightNow;
- (void)forceRefreshVCard:(BOOL)bRightNow;
- (void)updateLastMatchScore;
- (NSString*)buddyDeactivatedStatusString;
- (NSString*)buddyStatusString;
- (void)updateAccountState;
- (BOOL)isChatDisable;
- (BOOL)isCanNotOpenSession;
- (BOOL)isMeetDisable;
- (BOOL)isShowPresence;
- (BOOL)canCallByExtension;
- (void)updateSignatureAsClosedReminder;
- (void)updateSignatureOutOfDate;
#if defined(__cplusplus)
- (void)getSipDirectNumbers:(std::vector<Cmm::CString>)numbers;
#endif
- (NSString*)getVoiceString;
- (BOOL)isLinkedSameOrg;
- (BOOL)isBuddyCanChatAndMeeting;
- (BOOL)isEmptyAccountList;
@end

NS_ASSUME_NONNULL_END

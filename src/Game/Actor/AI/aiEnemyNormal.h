#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <mc/seadJobQueue.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/awnAwareDataList.h"
#include "KingSystem/ActorSystem/Awareness/awnAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actMessageSender.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

#include "checkSize.h"
namespace ksys::awn {
class AwarenessFilter;
}

namespace ksys::act {
class AwarenessInstance;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {
class NoticedActorLinks;

namespace NPC {
bool isFlagBit2000Set(ksys::act::ActorLinkConstDataAccess& access);
bool hasConfrontAI(ksys::act::ActorLinkConstDataAccess& access);
}  // namespace NPC

}  // namespace uking::act

enum class NoticeType : int {
    Resign = -1,  // Resignation
    None = 0,
    Player = 1,
    Sound = 2,
    Terror = 3,
    Suspicious = 4,
    Presence = 5,
    ActiveAlly = 6,
    UnwellAlly = 7,
    Attack = 8,
};

struct ChangeMeStruct {
    NoticeType mNoticeType;
    u8 _4;
};

// NoticeResponse
// Worked from EnemyNormal
// Could be called something else
struct NoticeResponse {
    NoticeType mNoticeType = NoticeType::Resign;  // notice type (getNoticeType)
    int _4 = 0;                                   // unknown (1, 2)
    u16 mFlags_8 = 0x800;                         // flags
};

// TargetInfo:
// Worked from EnemyNormal::tryGetNoticedTargetInfo
// Could be called something else or have a larger size
struct TargetInfo {
    ksys::act::BaseProcLink* mBaseProcLink = nullptr;  // 0x0
    sead::Matrix34f mMtx = sead::Matrix34f::zero;      // 0x8
    sead::Vector3f mPos = sead::Vector3f::zero;        // 0x38
    u8 mFlags = 0;                                     // 0x44
};

namespace uking::ai {

class EnemyTarget;

class MessageReceiverLink {
public:
    MessageReceiverLink() = default;
    virtual ~MessageReceiverLink() = default;
    virtual void receive(ksys::Message* msg);
    virtual void resetPayload();
    ksys::act::BaseProcLink mBaseProcLink;  // 8
    ksys::MesTransceiverId mMsgId;          // 18
    bool mReceived;                         // 30
    int mValue;                             // 34
};

class MessageReceiverEnemyNotice : public MessageReceiverLink {
public:
    MessageReceiverEnemyNotice() = default;
    virtual ~MessageReceiverEnemyNotice() = default;
    virtual void resetPayload() override;

    ksys::act::BaseProcLink mBaseProcLink_38[2];  // 38

    int _58;
    u32 _5c;
    sead::Vector3f mPos;
    bool _6c;
};

class MessageReceiverAttackerNotice : public MessageReceiverLink {
public:
    MessageReceiverAttackerNotice() = default;
    ~MessageReceiverAttackerNotice() = default;
    virtual void resetPayload() override;
    ksys::act::BaseProcLink mBaseProcLink_38[2];  // 38
    sead::Matrix34f mMtx;
};

KSYS_CHECK_SIZE_NX150(MessageReceiverLink, 0x38);
KSYS_CHECK_SIZE_NX150(MessageReceiverEnemyNotice, 0x70);
KSYS_CHECK_SIZE_NX150(MessageReceiverAttackerNotice, 0x88);

void resetEnemyTarget(ksys::act::Actor* actor);

void sendMessageToLinkedActorsByTag(ksys::act::Actor* actor, uking::act::MessageSender* msg,
                                    const char* tag);

uking::act::NoticedActorLinks* getEnemyOrNpcNoticedActorLinks(ksys::act::Actor* actor);

void removeNoticedActorLinkFlagsFromAll(ksys::act::BaseProcLink* actor, u32 flags);

void addNoticedActorLink(uking::act::NoticedActorLinks* links, ksys::act::BaseProcLink* base,
                         int flag);

sead::Vector3f* getEnemyTargetPos(ksys::act::Actor* actor);

ksys::act::BaseProcLink* getEnemyTargetLinkOrEmpty(ksys::act::Actor* actor);
ksys::act::BaseProcLink* getEnemyTargetLink(ksys::act::Actor* actor);

bool isDamageReactionBlockingCombatMaybe(ksys::act::Actor* actor);

void removeNoticedActorLinkFlagsFromAll(uking::act::NoticedActorLinks* links, int flag);

bool isPlayerDisguisedAsActorTeam(ksys::act::Actor* actor, ksys::act::BaseProcLink* target);

bool hasEnemyTarget(ksys::act::Actor* actor);

bool isLinkedNpcFlagBit2000Set(ksys::act::BaseProcLink* target);

void setEnemyTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* link, sead::Matrix34f* mtx,
                    sead::Vector3f* pos);

class EnemyNormal : public ksys::act::ai::Ai {
    class MessageSenderPos : public uking::act::MessageSender {
    public:
        MessageSenderPos();
        virtual ~MessageSenderPos() = default;
        sead::Vector3f pos;
        sead::JobQueueLock mLock;
        void* getUserData() override;
    };
    class MessageSenderEnemyNotice : public uking::act::MessageSender {  // Size 0x58 (88)
    public:
        MessageSenderEnemyNotice();
        virtual ~MessageSenderEnemyNotice() = default;

        ksys::act::BaseProcLink mBaseProcLink_1;  // 18
        ksys::act::BaseProcLink mBaseProcLink_2;  // 28
        int mFlags1;                              // 38
        int mFlags2;                              // 38
        sead::Vector3f mPos;                      // 40
        bool _4c;                                 // 4c
        u8 _4b[3];                                // 4b
        sead::JobQueueLock mLock;                 // 50

        void* getUserData() override;
    };

    SEAD_RTTI_OVERRIDE(EnemyNormal, ksys::act::ai::Ai)
public:
    explicit EnemyNormal(const InitArg& arg);
    ~EnemyNormal() override;

    void changeToTerrorNotice(TargetInfo* info);
    void changeToSoundNoticeState(TargetInfo* info);
    void changeToPresenceNotice(TargetInfo* info);
    bool addNoticedSoundSourceLink();
    void recordNoticePosAndNotifyLinkedActorsIfNearHome(sead::Vector3f& pos);
    bool isTargetOutsideTerritory(bool flag);
    float getTerritoryAreaForTarget(ksys::act::BaseProcLink* target);
    void updateTimersAndFlags();
    void clearOutsideTerritoryFlagMaybe();
    bool tryFillTargetInfoAnySource(TargetInfo* info, NoticeType type, NoticeResponse* notice);
    bool fillTargetInfoFromEnemyTarget(TargetInfo* info, NoticeType type, NoticeResponse* notice);
    ksys::awn::AwarenessSource* findAwarenessSourceForNoticeKind(bool state, NoticeType type,
                                                                 int _4, u16* flags);
    bool tryGetCurrentTargetInfoByKind(TargetInfo* info, NoticeType type, NoticeResponse* notice);

    bool getSoundTargetInfo(TargetInfo* info, NoticeResponse* notice);

    bool isValidTargetCandidate(NoticeType type, ksys::act::BaseProcLink* target, u16* flags);

    void changeToNoticeStateByKind(NoticeType type, TargetInfo* info);

    void changeToPlayerFound(TargetInfo* info);
    void changeToSuspiciousPersonFound(TargetInfo* info);
    void changeToActiveAllyFound(TargetInfo* info);
    void changeToUnwellAllyFound(TargetInfo* info);

    void notifyAwarenessSourcesInRange();
    void getNextStateOnChildEnd(ChangeMeStruct* notice);
    void notifyNearbyAwarenessSources(bool enabled);
    bool tryNoticePlayerAndChangeToPlayerFound(bool state);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    // vTable
    //
    // ksys::act::ai::ActionBase
    // 0 checkDerivedRuntimeTypeInfo
    // 1 getRuntimeTypeInfo
    // 2 dtor
    // 3 dtorDelete
    // 4 bool isFailed();
    // 5 bool isFinished();
    // 6 bool isChangeable();
    // 7 bool hasPreDeleteCb();
    // 8 bool hasUpdateForPreDeleteCb();
    // 9 void applyParams();
    // 10 bool oneShot_();
    // 11 bool init_(sead::Heap* heap);
    // 12 void enter_(InlineParamPack* params);
    // 13 bool reenter_(ActionBase* other, bool x);
    // 14 void leave_();
    // 15 void loadParams_();
    // 16 bool handleMessage_(const Message& message);
    // 17 bool handleAck_(const MessageAck& message);
    // 18 bool updateForPreDelete();
    // 19 void onPreDelete();
    // 20 void calc();
    // 21 void getCurrentName(sead::BufferedSafeString* name, ActionBase* last) const;
    // 22 ActionBase* changeChildLater(const sead::SafeString& name)/
    // 23 void getParams(ParamNameTypePairs* pairs, bool update_use_count) const;
    // 24 s32 getNumChildren() const;
    // 25 bool initChildren(const AIDefSet& set, sead::Heap* heap);
    // 26 ActionBase* getCurrentChild() const;
    // 27 ActionType getType() const = 0;
    //     These do no exist in current implementation (should they?)
    // 28 reenter
    // 29 postLeave
    // 30 getChild
    //
    // ksys::act::ai::Ai
    // 31 void getNames(sead::BufferedSafeString* out) const;
    // 32 void calc_();
    // 33 void handlePendingChildChange_();
    //

    // Additiona EnemyNormal vTable functions
    //   Fix names and parameters

    virtual void changeToInitialState();            // 34
    virtual void resetTargetAndChangeToWait();      // 35
    virtual void changeToWaitOrGiveUpByHomeDist();  // 36
    virtual void changeToWait();                    // 37
    virtual void changeToGiveUp();                  // 38
    virtual void changeToLost();                    // 39
    virtual void changeToAnger();                   // 40
    virtual void resetAwarenessRange();             // 41
    virtual void enlargeAwarenessRange();           // 42
    virtual void updateNoticedSoundSource();        // 43
    virtual bool isValidSoundPos();                 // 44
                                                    // 45
    virtual bool isOutsideTerritory(sead::Vector3f* pos, ksys::act::BaseProcLink* link, bool flag);
    virtual bool isInTerritory(sead::Vector3f* pos, ksys::act::BaseProcLink* link);  // 46
                                                                                     // 47
    virtual void* findAwarenessEntryInTerritory(ksys::act::AwarenessInstance* aware,
                                                ksys::awn::AwarenessFilter* filter);
    virtual void getTerritoryCenterPos(sead::Vector3f& pos);             // 48
    virtual void getNoticeResponse();                                    // 49
    virtual void getNoticeResponseOnChidEnd();                           // 50
    virtual bool isInNoticeState();                                      // 51
    virtual int getNoticeType(int index);                                // 52
    virtual int getNumNoticeTypes();                                     // 53
    virtual bool isWaiting();                                            // 54
    virtual bool isGivingUpOrLost();                                     // 55
    virtual bool findNoticeTarget();                                     // 56
    virtual void setNoticeTarget(NoticeType type, TargetInfo* info);     // 57
    virtual void onNoticeTargetSet();                                    // 58
    virtual void updateChildTarget();                                    // 59
    virtual void getNextStateOnChildEnd();                               // 60
    virtual void getNextStateOnChildChangeable(ChangeMeStruct* notice);  // 61
    virtual void applyNextStateFlags(ChangeMeStruct* notice);  // 62 Argument may be incorrect
    virtual bool overrideNextState();                          // 63
    virtual void resetTarget();                                // 64
    virtual bool allocTargetInfoMaybe(sead::Heap* heap);       // 65
    virtual bool findNoticeableSound(TargetInfo* info, NoticeResponse* notice);  // 66
    virtual void findNoticeTargetCandidate();                                    // 67
    virtual bool findTerrorSource(TargetInfo* info, int flag);                   // 68
    virtual void changeToAttackReaction(TargetInfo* info);                       // 69
    virtual bool shouldGiveUpMaybe();                                            // 70
    virtual void findAttackReactionTarget();                                     // 71
    virtual void findInitialTarget();                                            // 72
    virtual bool shouldIgnoreNoticeMessages();                                   // 73

protected:
    // aitree_variable at offset 0x38
    int* mPlayerSoundSealRefCount_a{};
    // aitree_variable at offset 0x40
    int* mSealNoPlayerAwnRequestCount_a{};
    EnemyTarget* mEnemyTarget;                 // 0x48 allocTargetInfoMaybe
    ksys::act::BaseProcLink mBaseProcLink_50;  // 0x50
    sead::Vector3f mEnemyTargetPos{};          // 0x60
    u8 _6c[0x4];                               // 0x6c
    // static_param at offset 0x70
    const int* mWeaponIdx_s{};
    // static_param at offset 0x78
    const int* mSoundLostTimer_s{};
    // static_param at offset 0x80
    const int* mNoActionReactTimeMin_s{};
    // static_param at offset 0x88
    const int* mNoActionReactTimeMax_s{};
    // static_param at offset 0x90
    const float* mTerritoryArea_s{};
    // static_param at offset 0x98
    const float* mNpcTerritoryArea_s{};
    // static_param at offset 0xa0
    const float* mNoPlayerTerritoryArea_s{};
    // static_param at offset 0xa8
    const float* mSpreadDist_s{};
    // static_param at offset 0xb0
    const float* mEnlargeAwnRatio_s{};
    // static_param at offset 0xb8
    const float* mNoticeTerrorLevel_s{};
    // static_param at offset 0xc0
    const float* mSpeadDist2_s{};
    // static_param at offset 0xc8
    const float* mHomePosRadius_s{};
    // static_param at offset 0xd0
    const float* mSubsTerritoryArea_s{};
    // static_param at offset 0xd8
    const float* mLostExtinguishFireDist_s{};
    // static_param at offset 0xe0
    const float* mShortRangeTerritoryArea_s{};
    // static_param at offset 0xe8
    const float* mCloseRangeTerritoryArea_s{};
    // static_param at offset 0xf0
    const float* mPressBreakObject_s{};
    // static_param at offset 0xf8
    const float* mTerritoryHeight_s{};
    // static_param at offset 0x100
    const bool* mIsMindDoubtTarget_s{};
    // static_param at offset 0x108
    sead::SafeString mFortressTag_s{};
    // map_unit_param at offset 0x118
    const float* mTerritoryArea_m{};

    float mTime;                                        // 120;
    int mTimeMin;                                       // 124
    int mTimeMax;                                       // 128
    bool mAction;                                       // 12c
    MessageSenderEnemyNotice mSendEnemyNotice;          // 130
    MessageReceiverEnemyNotice mRecvEnemyNotice;        // 188
    int _1f8;                                           // 1f8
    int _1fc;                                           // 1fc
    MessageReceiverAttackerNotice mRecvAttackerNotice;  // 200
    u8 pad_288[88];                                     // 288
    MessageSenderPos mMsgSendPos;                       // 2e0
    u8 pad_308[80];                                     // 308
    float mSoundLostTimer_358;                          // 358
    float mSoundLostTimer_35c;                          // 35c
    float _360;                                         // 360
    float mTimer_364;                                   // 364
    float mTimer_368;                                   // 368
    float mTimer_36c;                                   // 368
    float mTimer_370;                                   // 370
    u8 _374[0x390 - 0x374];                             // 374
    ksys::act::BaseProcLink mBaseProcLink_390;          // 390 (Ally Active and Unwell)
    sead::Vector3f mAllyPos;                            // 3a0 Ally Position Active an Unwell
    int mFlagsEN;                                       // 3ac
    float* mTerritoryArea;                              // 3b0
    float mSubTerritoryArea;                            // 3b8
    u8 _3bc[20];                                        // 3c0
};

KSYS_CHECK_SIZE_NX150(EnemyNormal, 0x3d0);

class EnemyTarget {
public:
    EnemyTarget() = default;
    ~EnemyTarget() = default;

    int mFlags = -1;
    int _4;
    void* _8 = 0;
    sead::Matrix34f mMtx_10 = sead::Matrix34f::zero;
    sead::Vector3f _40 = sead::Vector3f::zero;
    bool _4c = false;
    ksys::act::BaseProcLink mBaseProcLink_50{};
    int _60 = 0;
    int _64;
};
KSYS_CHECK_SIZE_NX150(EnemyTarget, 0x68);

}  // namespace uking::ai

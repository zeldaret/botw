#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

// TargetInfo:
// Worked from EnemyNormal::tryGetNoticedTargetInfo
// Could be called something else or have a larger size
struct TargetInfo {
    ksys::act::BaseProcLink* mBaseProcLink;
    sead::Matrix34f mMtx;
    sead::Vector3f mPos;  // 0x38
    u8 flag;
};

void resetEnemyTarget(ksys::act::Actor* actor);
ksys::act::Actor* getEnemyOrNpcNoticedActorLinks(ksys::act::Actor* actor);
void removeNoticedActorLinkFlagsFromAll(ksys::act::Actor* actor, u32 flags);
void addNoticedActorLink(ksys::act::Actor* actor, ksys::act::BaseProcLink* base, int flag);

class EnemyNormal : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyNormal, ksys::act::ai::Ai)
public:
    explicit EnemyNormal(const InitArg& arg);
    ~EnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isWaiting();
    bool isGivingUpOrLost();
    bool isInNoticeState();
    bool shouldIgnoreNoticeMessages();
    int getNoticeType(int index);
    void resetTarget();

    void changeToTerrorNotice(TargetInfo* info);
    void changeToSoundNoticeState(TargetInfo* info);
    void changeToPresenceNotice(TargetInfo* info);
    void changeToAttackReaction(TargetInfo* info);
    void recordNoticePosAndNotifyLinkedActorsIfNearHome(sead::Vector3f& pos);

    virtual void changeToInitialState();    // vt34
    virtual void resetTargetAndChangeTo();  // vt35
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();

    // Add the rest of the EnemyNormal vtable entries
    //   Fix names and parameters

protected:
    // aitree_variable at offset 0x38
    int* mPlayerSoundSealRefCount_a{};
    // aitree_variable at offset 0x40
    int* mSealNoPlayerAwnRequestCount_a{};
    void* EnemyTarget;                         // 0x48 allocTargetInfoMaybe
    ksys::act::BaseProcLink mBaseProcLink_50;  // 0x50
    u8 _60[0x10];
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

    float mTime;   // 120;
    int mTimeMin;  // 124
    int mTimeMax;  // 128
    bool mAction;  // 12c
    // MessageSenderEmenyNotice mEnemyNotice;  // 130
    // int _184;                               // 184
    u8 remove[552];             // 130
    float mSoundLostTimer_358;  // 358
    float mSoundLostTimer_35c;  // 35c
    float _360;                 // 360
    float mTimer_364;           // 364
    float mTimer_368;           // 368
    float mTimer_36c;           // 368
    float mTimer_370;           // 370
    u8 _374[56];                // 374
    int mFlagsEN;               // 3ac
    u8 _3b0[32];                // 3b0
};

KSYS_CHECK_SIZE_NX150(EnemyNormal, 0x3d0);

}  // namespace uking::ai

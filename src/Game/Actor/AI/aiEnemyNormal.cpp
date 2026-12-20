
#include "Game/Actor/AI/aiEnemyNormal.h"
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
namespace uking::ai {

EnemyNormal::EnemyNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNormal::~EnemyNormal() = default;

bool EnemyNormal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyNormal::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyNormal::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSoundLostTimer_s, "SoundLostTimer");
    getStaticParam(&mNoActionReactTimeMin_s, "NoActionReactTimeMin");
    getStaticParam(&mNoActionReactTimeMax_s, "NoActionReactTimeMax");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mNpcTerritoryArea_s, "NpcTerritoryArea");
    getStaticParam(&mNoPlayerTerritoryArea_s, "NoPlayerTerritoryArea");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mEnlargeAwnRatio_s, "EnlargeAwnRatio");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
    getStaticParam(&mSpeadDist2_s, "SpeadDist2");
    getStaticParam(&mHomePosRadius_s, "HomePosRadius");
    getStaticParam(&mSubsTerritoryArea_s, "SubsTerritoryArea");
    getStaticParam(&mLostExtinguishFireDist_s, "LostExtinguishFireDist");
    getStaticParam(&mShortRangeTerritoryArea_s, "ShortRangeTerritoryArea");
    getStaticParam(&mCloseRangeTerritoryArea_s, "CloseRangeTerritoryArea");
    getStaticParam(&mPressBreakObject_s, "PressBreakObject");
    getStaticParam(&mTerritoryHeight_s, "TerritoryHeight");
    getStaticParam(&mIsMindDoubtTarget_s, "IsMindDoubtTarget");
    getStaticParam(&mFortressTag_s, "FortressTag");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getAITreeVariable(&mPlayerSoundSealRefCount_a, "PlayerSoundSealRefCount");
    getAITreeVariable(&mSealNoPlayerAwnRequestCount_a, "SealNoPlayerAwnRequestCount");
}

bool EnemyNormal::isWaiting() {
    return isCurrentChild("待機");  // Waiting / Stand by
}

bool EnemyNormal::isGivingUpOrLost() {
    // Giving Up / Resignation OR Lost
    return isCurrentChild("諦め") || isCurrentChild("見失い");
}

bool EnemyNormal::isInNoticeState() {
    // Resignation || Noticing a Sound || Found Friends while on the move || Found a Sick Friend ||
    // Sensing Threat
    return isCurrentChild("諦め") || isCurrentChild("音気づき") ||
           isCurrentChild("行動中仲間発見") || isCurrentChild("不調仲間発見") ||
           isCurrentChild("脅威感知");
}

bool EnemyNormal::shouldIgnoreNoticeMessages() {
    // Player Discovered || Resignation
    return isCurrentChild("プレイヤー発見") || isCurrentChild("諦め");
}

void EnemyNormal::resetTarget() {
    auto actor = getEnemyOrNpcNoticedActorLinks(mActor);
    if (actor) {
        removeNoticedActorLinkFlagsFromAll(actor, 8);
    }
    resetEnemyTarget(mActor);
}

void EnemyNormal::changeToTerrorNotice(TargetInfo* info) {
    mFlagsEN = mFlagsEN & ~0x8;
    int time = mTimeMin;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    mTime = time;
    mAction = false;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(info->mPos, "TargetPos", -1);
    mBaseProcLink_50.reset();
    changeChild("脅威感知", &pack);  // Threat Sensing
    recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
}

void EnemyNormal::changeToSoundNoticeState(TargetInfo* info) {
    ksys::act::Actor* actor;
    mFlagsEN = mFlagsEN & ~0x8;
    if (!ksys::act::isPlayerProfile(info->mBaseProcLink) &&
        (actor = getEnemyOrNpcNoticedActorLinks(mActor))) {
        addNoticedActorLink(actor, info->mBaseProcLink, 4);
    }

    int time = mTimeMin;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    mTime = time;
    mAction = false;

    auto value = *mSoundLostTimer_s;
    mSoundLostTimer_358 = value;
    mSoundLostTimer_35c = value;
    _360 = -1;

    ksys::act::ai::InlineParamPack pack;

    pack.addVec3(info->mPos, "TargetPos", -1);
    pack.addActor(*info->mBaseProcLink, "TargetActor", -1);
    changeChild("音気づき", &pack);  // Noticing a sound
    recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
}

void EnemyNormal::changeToPresenceNotice(TargetInfo* info) {
    mFlagsEN = mFlagsEN & ~0x8;

    int time = mTimeMin;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    mTime = time;
    mAction = false;

    ksys::act::ai::InlineParamPack pack;

    pack.addVec3(info->mPos, "TargetPos", -1);
    pack.addActor(*info->mBaseProcLink, "TargetActor", -1);
    changeChild("気配気づき", &pack);  // Notice a sign
    recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
}

// NON_MATCHING: Missing Awareness
void EnemyNormal::changeToAttackReaction(TargetInfo* info) {
    mFlagsEN = mFlagsEN & ~0x8;
    int time = mTimeMin;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    // auto actor = mActor;
    mAction = false;
    mTime = time;
    mTimer_364 = 0.0;
    mBaseProcLink_50.reset();

    ksys::act::ai::InlineParamPack pack;

    // auto aware = actor->getAwareness();
    m42();  // vt m42 enlargeAwarenessRange
    // int* flag = 0;
    // if (aware && aware->mFlags != 0 && (flag = aware->init())) {
    //     *flag = *flag | 1;
    // }

    pack.addVec3(info->mPos, "TargetPos", -1);
    mTimer_370 = 60.0;
    changeChild("攻撃反応", &pack);  // attack reaction
    recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
}

// NON_MATCHING: add vs ldr []
int NoticeTypes[] = {1, 2, 3, 4, 5, 6, 7, 8};
int EnemyNormal::getNoticeType(int index) {
    return NoticeTypes[index];
}

}  // namespace uking::ai

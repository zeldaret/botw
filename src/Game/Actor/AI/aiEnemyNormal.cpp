
#include "Game/Actor/AI/aiEnemyNormal.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class NoticedActorLinks;
}

namespace uking::ai {

EnemyNormal::EnemyNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNormal::~EnemyNormal() = default;

bool EnemyNormal::init_(sead::Heap* heap) {
    mFlagsEN = (mFlagsEN & ~0x6) | 0x2;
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

// NON_MATHCING
bool EnemyNormal::findTerrorSource(TargetInfo* info, int flag) {
    auto aware = mActor->getAwarenessInstance();
    ksys::awn::AwarenessSource* item = nullptr;
    if (aware) {
        if (!((flag + 9) & 0x10)) {
            if (!aware->mAwarenessTerrorSensor) {
                return false;
            }
            auto list = &aware->mAwarenessTerrorSensor->mAwareDataList;
            if (list->size() < 1) {
                return false;
            }
            item = list->at(0);
        } else {
            ksys::awn::IsNotTerrorSourceActorFilter filter;
            if (!aware->mAwarenessTerrorSensor) {
                item = nullptr;
            } else {
                item = aware->mAwarenessTerrorSensor->mAwareDataList.findNext(
                    (ksys::awn::AwarenessFilter*)&filter);
            }
        }
    }
    if (item && *mNoticeTerrorLevel_s <= item->mTerrorLevel) {
        info->mBaseProcLink = &item->mBaseProcLink;
        info->mPos = item->mPos;
        info->mMtx = item->mMtx;
        return true;
    }
    return false;
}

void EnemyNormal::recordNoticePosAndNotifyLinkedActorsIfNearHome(sead::Vector3f& notice_pos) {
    sead::Vector3f pos;
    mActor->getHomePos(pos);
    auto mtx = mActor->getMtx();
    float dx = pos.x - mtx.m[0][3];
    float dz = pos.z - mtx.m[2][3];
    float dist = sqrt(dx * dx + dz * dz);
    if (dist < *mHomePosRadius_s) {
        mMsgSendPos.mLock.lock();
        mMsgSendPos.pos = notice_pos;
        mMsgSendPos.mLock.unlock();
        sendMessageToLinkedActorsByTag(mActor, &mMsgSendPos, mFortressTag_s.cstr());
    }
}

bool EnemyNormal::getSoundTargetInfo(TargetInfo* info) {
    if (!findNoticeableSound()) {
        if (mTimer_368 > 0.0 || !mRecvEnemyNotice.mReceived || mRecvEnemyNotice._58 != 1) {
            return false;
        }
        auto links = getEnemyOrNpcNoticedActorLinks(mActor);
        ksys::act::BaseProcLink* link = &mRecvEnemyNotice.mBaseProcLink_38[0];
        if (links && links->hasLinkWithFlags(*link, 4, 0)) {
            return false;
        }
        info->mBaseProcLink = link;
        info->mPos = mRecvEnemyNotice._60;
        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(link, &access);
        info->mMtx = access.getActorMtx();
    }
    return true;
}

void EnemyNormal::clearOutsideTerritoryFlagMaybe() {
    if (mFlagsEN & 4) {
        if (!uking::act::PlayerInfo::instance()) {
            mSubTerritoryArea = 0.0;
            mFlagsEN &= ~4;
        } else {
            auto link = &uking::act::PlayerInfo::instance()->getPlayerLink();
            sead::Vector3f pos;
            mActor->getMtx().getTranslation(pos);
            if (isInTerritory(&pos, link)) {
                ksys::act::ActorLinkConstDataAccess access;
                ksys::act::acquireActor(link, &access);
                sead::Vector3f pos;
                access.getActorMtx().getTranslation(pos);
                if (isInTerritory(&pos, link)) {
                    mSubTerritoryArea = 0.0;
                    mFlagsEN &= ~4;
                }
            }
        }
    }
}

void EnemyNormal::applyNextStateFlags(ChangeMeStruct* notice) {
    uking::act::NoticedActorLinks* links;
    if ((links = getEnemyOrNpcNoticedActorLinks(mActor))) {
        removeNoticedActorLinkFlagsFromAll(links, 8);
    }
    u8* flags = &notice->_4;
    if (*flags & 1) {
        mFlagsEN |= 4;
        if (*mTerritoryArea > 2 * *mSubsTerritoryArea_s) {
            mSubTerritoryArea = -*mSubsTerritoryArea_s;
        } else {
            mSubTerritoryArea = *mTerritoryArea * -0.5;
        }
        flags = &notice->_4;
    }
    if (*flags & 2) {
        mRecvEnemyNotice.mReceived = false;
        mRecvEnemyNotice.mBaseProcLink.reset();
        (&mRecvEnemyNotice)->resetPayload();
        if (!mRecvAttackerNotice.mReceived && (mFlagsEN & 2) == 0) {
            mFlagsEN |= 2;
            auto lodState = mActor->getLodState();
            if (lodState) {
                lodState->setFlag14(0x2000000);
            }
        }
    }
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
    uking::act::NoticedActorLinks* actor;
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

void EnemyNormal::changeToWait() {
    mFlagsEN = mFlagsEN & ~0xc;
    mSubTerritoryArea = 0.0;
    resetAwarenessRange();
    mBaseProcLink_50.reset();
    mTimer_364 = 0.0;

    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f center;
    getTerritoryCenterPos(center);
    pack.addVec3(center, "CentralPos", -1);
    changeChild("待機", &pack);  // stand-by
}

bool EnemyNormal::tryFillTargetInfoAnySource(TargetInfo* info, int type, NoticeResponse* notice) {
    if (!fillTargetInfoForEnemyTarget(info, type, notice)) {
        if ((notice->mFlags_8 & 2) != 0) {
            return false;
        }
        auto aware = findAwarenessSourceForNoticeKind(isInNoticeState(), type, notice->_4,
                                                      &notice->mFlags_8);
        if (!aware) {
            return tryGetCurrentTargetInfoByKind(info, type, notice);
        }
        info->mBaseProcLink = &aware->mBaseProcLink;  // 8
        info->mPos = aware->mPos;                     // 0x88,0x8c,0x90
        info->mMtx = aware->mMtx;                     // 0x58 (0x30)
        if ((notice->mFlags_8 & 4)) {
            info->mFlags |= 1;
        } else {
            info->mFlags &= ~1;
        }
    }
    return true;
}

void EnemyNormal::changeToLost() {
    if (isCurrentChild("プレイヤー発見")) {  // Player discovered
        mFlagsEN |= 8;
    }
    auto recv = &mRecvEnemyNotice;  // Needs vtable, base object bypasses this
    recv->mReceived = false;
    recv->mBaseProcLink.reset();
    recv->resetPayload();

    if (mRecvAttackerNotice.mReceived == false && (mFlagsEN & 2) == 0) {
        mFlagsEN |= 2;
        auto lodState = mActor->getLodState();
        if (lodState) {
            lodState->setFlag14(0x2000000);
        }
    }
    resetAwarenessRange();
    mBaseProcLink_50.reset();
    mTimer_364 = 50.0;
    changeChild("見失い", nullptr);  // Losing sight of
}

// NON_MATHCING: Needs DamageMgr and vtable functions
void EnemyNormal::updateTimersAndFlags() {
    clearOutsideTerritoryFlagMaybe();
    if (0 <= mTimer_368) {
        ksys::Timer::update(&mTimer_368, -1.0);
    }
    auto mgr = mActor->getDamageMgr();
    if (mgr) {
        // int thing;
        //  thing  mgr->something_0x40();
        if (!mAction) {
            // if (thing - 1U < 5 && (0x13U >> (u32)(thing - 1U & 0x1f) & 1)) {  // yuck
            //     mAction = true;
            // }
        } else {
            ksys::Timer::update(&mTime, -1.0);
        }
    }
    if (0.0 < mTimer_364) {
        ksys::Timer::update(&mTimer_364, -1.0);
    }
    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000)) {
        mFlagsEN = mFlagsEN | 1;
    } else {
        mFlagsEN = mFlagsEN & ~1;
    }
}
void EnemyNormal::changeToWaitOrGiveUpByHomeDist() {
    sead::Vector3f pos;
    sead::Vector3f center;
    getTerritoryCenterPos(center);
    pos = center - mActor->getMtx().getTranslation();
    if (pos.length() < *mHomePosRadius_s) {
        changeToWait();
    } else {
        changeToGiveUp();
    }
}

bool EnemyNormal::shouldGiveUpMaybe() {
    if (!isDamageReactionBlockingCombatMaybe(mActor) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1)) {
        return isOutsideTerritory(getEnemyTargetPos(mActor), getEnemyTargetLinkOrEmpty(mActor),
                                  false);
    }
    return true;
}

float EnemyNormal::getTerritoryAreaForTarget(ksys::act::BaseProcLink* target) {
    if (!target || !target->hasProc()) {
        return *mTerritoryArea;
    } else {
        if (!isNPCProfile(target)) {
            if (isPlayerProfile(target) || isNotLivingCreature(target)) {
                return *mTerritoryArea + mSubTerritoryArea;
            }
            return *mNoPlayerTerritoryArea_s;
        } else {
            return *mNpcTerritoryArea_s;
        }
    }
}

bool EnemyNormal::allocTargetInfoMaybe(sead::Heap* heap) {
    auto target = new (heap) EnemyTarget;
    mEnemyTarget = target;
    return target != nullptr;
}

bool EnemyNormal::isTargetOutsideTerritory(bool flag) {
    return isOutsideTerritory(getEnemyTargetPos(mActor), getEnemyTargetLinkOrEmpty(mActor), flag);
}

void EnemyNormal::resetTargetAndChangeToWait() {
    resetTarget();
    changeToWait();
}

bool EnemyNormal::overrideNextState() {
    return false;
}

bool EnemyNormal::isValidSoundPos() {
    return true;
}

void EnemyNormal::getTerritoryCenterPos(sead::Vector3f& pos) {
    return mActor->getHomePos(pos);
}

int EnemyNormal::getNumNoticeTypes() {
    return 9;
}

bool EnemyNormal::findNoticeTarget() {
    return false;
}

void EnemyNormal::onNoticeTargetSet() {}

void EnemyNormal::updateNoticedSoundSource() {
    addNoticedSoundSourceLink();
}

// Where does the NoticeTypes actually go
int EnemyNormal::getNoticeType(int index) {
    int NoticeTypes[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    return NoticeTypes[index];
}

void* EnemyNormal::findAwarenessEntryInTerritory(ksys::act::AwarenessInstance* aware,
                                                 ksys::awn::AwarenessFilter* filter) {
    ksys::awn::AwarenessSource* item;
    while (true) {
        if (!aware->mAwarenessSightSensor) {
            break;
        }
        if (!(item = aware->mAwarenessSightSensor->mAwareDataList.findNext(filter))) {
            break;
        }
        if (!isOutsideTerritory(&item->mPos, &item->mBaseProcLink, 0)) {
            return item;
        }
    }
    return nullptr;
}

bool EnemyNormal::isOutsideTerritory(sead::Vector3f* pos, ksys::act::BaseProcLink* target,
                                     bool flag) {
    sead::Vector3f actor_pos;
    auto m = &mActor->getMtx();
    actor_pos.x = m->m[0][3];
    actor_pos.y = m->m[1][3];
    actor_pos.z = m->m[2][3];

    if ((!flag && !isInTerritory(&actor_pos, target))) {
        return true;
    }
    if (target->hasProcInCalcState() && !isInTerritory(pos, target)) {
        return true;
    }
    return false;
}

void EnemyNormal::changeToAttackReaction(TargetInfo* info) {
    mFlagsEN = mFlagsEN & ~0x8;
    int time = mTimeMin;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    auto actor = mActor;
    mTime = time;
    mAction = false;
    mTimer_364 = 0.0;
    mBaseProcLink_50.reset();

    ksys::act::ai::InlineParamPack pack;

    pack.addVec3(info->mPos, "TargetPos", -1);
    enlargeAwarenessRange();

    u8* flag;
    auto aware = actor->getAwarenessInstance();
    if (aware && aware->mAwarenessSightSensor &&
        (flag = aware->mAwarenessSightSensor->getAlertFlags())) {
        *flag = *flag | 1;
    }

    mTimer_370 = 60.0;
    changeChild("攻撃反応", &pack);  // attack reaction
    recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
}

void EnemyNormal::enlargeAwarenessRange() {
    auto aware = mActor->getAwarenessInstance();
    if (aware) {
        aware->setSensorRangeScaleAll(*mEnlargeAwnRatio_s);
    }
}

void EnemyNormal::resetAwarenessRange() {
    auto aware = mActor->getAwarenessInstance();
    if (aware) {
        aware->setSensorRangeScaleAll(1);
        auto sensor = aware->mAwarenessSightSensor;
        u8* flags;
        if (sensor && (flags = sensor->getAlertFlags())) {
            *flags = *flags & ~1;
        }
    }
}

void MessageReceiverAttackerNotice::resetPayload() {}

void MessageReceiverEnemyNotice::resetPayload() {
    _58 = 0x7fffffff;
    _5c = 0;
    _60.set(sead::Vector3f::zero);

    mBaseProcLink_38[1].reset();
    mBaseProcLink_38[0].reset();
    _6c = false;
}

}  // namespace uking::ai

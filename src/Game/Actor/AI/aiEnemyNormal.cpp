
#include "Game/Actor/AI/aiEnemyNormal.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"

#include <float.h>

namespace uking::ai {

EnemyNormal::EnemyNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNormal::~EnemyNormal() = default;

bool EnemyNormal::init_(sead::Heap* heap) {
    mFlagsEN = (mFlagsEN & ~0x6) | 0x2;
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    auto aware = mActor->getAwarenessInstance();
    if (aware) {
        resetAwarenessRange();
        aware->enable();
    }
    if (0.0 < *mTerritoryArea_m) {
        mTerritoryArea = (float*)mTerritoryArea_m;
    } else {
        mTerritoryArea = (float*)mTerritoryArea_s;
    }
    mTimer_364 = 0.0;
    mTimer_368 = 0.0;
    changeToInitialState();
    mTimer_36c = 15.0;
    mFlagsEN = 0;
    mFlagsEN = mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::_2000000) | 2;
    auto lodState = mActor->getLodState();
    if (lodState) {
        lodState->setFlag14(0x2000000);
    }
    auto minTime = *mNoActionReactTimeMin_s;
    auto maxTime = *mNoActionReactTimeMax_s;
    auto time = minTime;
    if (minTime >= maxTime) {
        time = maxTime;
    }
    if (minTime <= maxTime) {
        minTime = maxTime;
    }
    mTimeMin = time;
    mTimeMax = minTime;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    mTime = time;
    mAction = false;

    (&mRecvDamageField)->reset();
}

void EnemyNormal::leave_() {
    // ksys::act::ai::Ai::leave_();
    if (mActor->getAwarenessInstance()) {
        mActor->getAwarenessInstance()->disable();
    }
    if ((mFlagsEN & 0x2) == 0) {
        mFlagsEN |= 0x2;
        auto lodState = mActor->getLodState();
        if (lodState) {
            lodState->setFlag14(0x2000000);
        }
    }
    (&mRecvEnemyNotice)->reset();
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

inline void setInfoFromLink(ksys::act::BaseProcLink* target, TargetInfo* info) {
    info->mBaseProcLink = target;
    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(target, &access);
    access.getActorMtx().getTranslation(info->mPos);
    info->mMtx = access.getActorMtx();
}

void EnemyNormal::calc_() {
    EnemyNormalState state;

    auto child = getCurrentChild();
    updateChildTarget();
    bool enabled = true;
    if (!isCurrentChild(playerDiscovered)) {
        if (isCurrentChild(suspiciousPerson)) {
            enabled = false;
            shareEnemyTarget(enabled);
        }
    } else {
        enabled = true;
        shareEnemyTarget(enabled);
    }
    updateTimersAndFlags();
    notifyAwarenessSourcesInRange();
    if (isGivingUpOrLost()) {
        sendMessageToNearbyUnheldWeapons();
    }

    if (!child->isFinished() && !child->isFailed()) {
        if (!child->isChangeable()) {
            return;
        }

        if (tryChangeToNoticeStateAndResetNoticeMessages(0)) {
            return;
        }
        state.mState = EnemyState::Normal;
        state.mFlags = 0;
        getNextStateOnChildChangeable(&state);

        if (overrideNextState(&state)) {
            applyNextStateFlags(&state);
            return;
        }
        if (state.mState == EnemyState::HasTarget) {
            applyNextStateFlags(&state);
            changeToAnger();
            return;
        }
        if (state.mState == EnemyState::Searching) {
            applyNextStateFlags(&state);
            changeToWaitOrGiveUpByHomeDist();
            return;
        }
        if (state.mState == EnemyState::Waiting) {
            applyNextStateFlags(&state);
            changeToLost();
            return;
        }

        return;
    } else {
        if (tryChangeToNoticeStateAndResetNoticeMessages(1)) {
            return;
        }
        auto actor = mActor;
        if (auto enemy = sead::DynamicCast<uking::act::Enemy>(actor)) {
            enemy->_e84 = enemy->_e84 & 0xfffffffd;
        }
        resetEnemyTarget(mActor);
        state.mState = EnemyState::Normal;
        state.mFlags = 0;
        getNextStateOnChildEnd(&state);
    }
    if (overrideNextState(&state)) {
        applyNextStateFlags(&state);
        return;
    }
    if (state.mState == EnemyState::HasTarget) {
        applyNextStateFlags(&state);
        changeToAnger();
        return;
    }
    if (state.mState == EnemyState::Searching) {
        applyNextStateFlags(&state);
        changeToWaitOrGiveUpByHomeDist();
        return;
    }
    if (state.mState == EnemyState::Waiting) {
        applyNextStateFlags(&state);
        changeToLost();
        return;
    }
    if (state.mState != EnemyState::HasTarget) {
        resetTarget();
        changeToWait();
        return;
    }
}

void EnemyNormal::changeToInitialState() {
    auto actor = mActor;
    uking::act::Enemy* enemy;
    enemy = sead::DynamicCast<uking::act::Enemy>(actor);

    clearOutsideTerritoryFlagMaybe();
    TargetInfo info;
    NoticeResponse notice;
    notice.mNoticeType = NoticeType::GiveUp;
    notice.mKind = 0;
    notice.mFlags_8 = 0;
    if (((u8)enemy->_e84 & 0x2) || !*mIsMindDoubtTarget_s) {
        notice.mFlags_8 = 8;
    } else {
        notice.mFlags_8 = 0;
    }

    auto target = findInitialTarget(&info, &notice);
    if (!target) {
        actor = mActor;
        enemy = sead::DynamicCast<uking::act::Enemy>(actor);
        if (!actor                                                                    //
            || !enemy ||                                                              //
            enemy->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::_2000000) ||  //
            !fillTargetInfoFromEnemyTarget(&info, NoticeType::Sound, &notice) ||      //
            *info.mBaseProcLink != enemy->mEnemyTargetInfo.mBaseProcLink              //
        ) {
            if (*mIsMindDoubtTarget_s) {
                actor = mActor;
                enemy = sead::DynamicCast<uking::act::Enemy>(actor);
                if (actor && enemy &&
                    fillTargetInfoFromEnemyTarget(&info, NoticeType::Terror, &notice)) {
                    info.mFlags |= 1;
                    setNoticeTarget(NoticeType::Suspicious, &info);
                    onNoticeTargetSet(NoticeType::Suspicious, &info);
                    changeToSuspiciousPersonFound(&info);
                    return;
                }
            }
            auto rx_target = findAttackReactionTarget(&info, &notice);
            if (!rx_target) {
                if (!shouldGiveUpMaybe()) {
                    resetTargetAndChangeToWait();
                } else {
                    EnemyNormalState state;
                    state.mFlags = 0;
                    state.mState = EnemyState::Searching;
                    applyNextStateFlags(&state);
                    changeToGiveUp();
                }
            } else {
                setNoticeTarget(NoticeType::Attack, &info);
                onNoticeTargetSet(NoticeType::Attack, &info);
                changeToAttackReaction(&info);
            }
        } else {
            info.mFlags |= 1;
            setNoticeTarget(NoticeType::Player, &info);
            onNoticeTargetSet(NoticeType::Player, &info);
            changeToPlayerFound(&info);
        }
    } else {
        setNoticeTarget(NoticeType::None, &info);
        onNoticeTargetSet(NoticeType::None, &info);
        changeToPlayerFound(&info);
        auto links = getEnemyOrNpcNoticedActorLinks(mActor);
        if (links) {
            links->removeFlagsFromAll(8);
        }
    }
}

// NON_MATCHING: Needs act::CombatActor and/or act::Enemy and DamageMgrDerived
// bool EnemyNormal::tryGetAttackerTargetInfoMaybe(TargetInfo* info) {
//     return true;
//}

// NON_MATCHING: Needs Chemical and chm::Body
// void EnemyNormal::sendMessageToNearbyUnheldWeapons() {
// auto chem = mActor->getChemicalStuff();
//}

// NON_MATCHING: Requires applyMemberFntoAiSubtree
// void EnemyNormal::updateChildTarget() {
//     auto child = getCurrentChild();
//     if (isCurrentChild("音気づき")) {  // Noticing a sound
//         if (!updateNoticedSoundSource()) {
//             if (FLT_EPSILON < mTimerSoundLost_358) {
//                 ksys::Timer::update(&mTimerSoundLost_358);
//             }
//         } else {
//             //child->applyMemberFnToAiSubtree_1(mEnemyTarget, "TargetPos", ksys::act::ai
//         }
//     }
// }
// NON_MATCHING: long multi-level if statement
// void EnemyNormal::getNoticeResponse(NoticeResponse *notice, int index) {
//}

inline void setEnemyNotice(EnemyNormal::MessageSenderEnemyNotice& msg,
                           ksys::act::BaseProcLink* target, ksys::act::Actor* actor, u8 flag) {
    auto pos = getEnemyTargetPos(actor);
    auto lock = &msg.mLock;
    lock->lock();
    //{
    msg.mBaseProcLink_1 = *target;
    msg.mBaseProcLink_2.acquire(actor, false);
    msg.mFlags1 = 0;
    msg.mFlags2 = 2;
    msg.mPos = *pos;
    msg._4c = flag;
    //}
    lock->unlock();
}

void EnemyNormal::shareEnemyTarget(bool enabled) {
    auto actor = mActor;
    if (mActor->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::_2000000)) {
        return;
    }
    if ((mFlagsEN & 0x1) == 0) {
        auto target = uking::ai::getEnemyTargetLink(actor);
        if (target) {
            setEnemyNotice(mSendEnemyNotice, target, mActor, enabled ? 1 : 0);
            notifyNearbyAwarenessSources(true);
        }
    } else if (*this->mSpeadDist2_s > 0.0) {
        auto state = uking::ai::getEnemyTargetTrackerState(actor);
        if (state == 2 || state == 3 || state == 5) {
            ksys::Timer::update(&mTimer_36c, -1.0);
            if (mTimer_36c < 0.0) {
                auto target = uking::ai::getEnemyTargetLink(mActor);
                if (target && target->hasProc()) {
                    mTimer_36c = 10.0;
                    setEnemyNotice(mSendEnemyNotice, target, mActor, enabled ? 1 : 0);
                    notifyNearbyAwarenessSources(false);
                }
            }
        }
    }

    auto links = getEnemyOrNpcNoticedActorLinks(mActor);
    if (links) {
        // for(auto &link: links->mLinks[i]) {
        // for (u64 i = 0; i < (u64)links->mLinks.size(); i++) {
        for (auto it = links->begin(0x40); it != links->end(); ++it) {
            //  auto link = &links->mLinks[i];
            // if (link->mBaseProcLink.hasProcInCalcState() && link->mFlags & 0x40) {
            auto target = getEnemyTargetLinkOrEmpty(mActor);
            const u8 flag = enabled ? 1 : 0;
            setEnemyNotice(mSendEnemyNotice, target, mActor, flag);
            mSendEnemyNotice.sendMessageToProcLink(&it->mBaseProcLink, 1);
            //}
        }
    }
}

// NON_MATCHING: Stack reorganization
bool EnemyNormal::tryGetAwarenessTargetInfo(TargetInfo* info) {
    sead::Vector3f pos;

    const ksys::res::GParamList* param = mActor->getParam()->getRes().mGParamList;
    auto enemy = (ksys::res::GParamListObjectEnemy*)param->getEnemy();

    if (*enemy->mIsMindFriend != 0) {
        auto links = getEnemyOrNpcNoticedActorLinks(mActor);
        if (links) {
            pos = mActor->getMtx().getTranslation();
            auto target = links->findNearestByFlags(0x100, pos);
            if (target->hasProcInCalcState()) {
                ksys::act::ActorLinkConstDataAccess access;
                ksys::act::acquireActor(target, &access);
                if (access.isStasisFlagSet()) {
                    access.getActorMtx().getTranslation(pos);
                    if (!isOutsideTerritory(&pos, target, 0)) {
                        setInfoFromLink(target, info);
                        return true;
                    }
                }
            }
        }
        auto aware = mActor->getAwarenessInstance();
        if (aware) {
            ksys::awn::AwarenessSource* item;
            ksys::awn::IsActorStasisFlagSetFilter filter;
            auto sensor = aware->mAwarenessSightSensor;
            if (sensor && (item = sensor->mAwareDataList.findNext(&filter))) {
                if (!isOutsideTerritory(&item->mPos, &item->mBaseProcLink, 0)) {
                    info->mBaseProcLink = &item->mBaseProcLink;
                    info->mPos = item->mPos;
                    info->mMtx = item->mMtx;
                    return true;
                }
            }
        }
    }
    if (0.0 < mTimer_368 || !mRecvDamageField.mReceived) {
        return false;
    }
    setInfoFromLink(&mRecvDamageField.mBaseProcLink, info);

    return true;
}

template <typename T>
class TBox {
public:
    T mValue;
    sead::JobQueueLock mLock;  // This does what we need

    inline void lock() { mLock.lock(); }
    inline void unlock() { mLock.unlock(); }
};

inline void MessageReceiverLink::copyMessageSource(const ksys::Message& msg) {
    auto& src = msg.getSource();
    mMsgId.queue_id = src.queue_id;
    mMsgId.id = src.id;
    mMsgId.receiver = src.receiver;
    mMsgId.self_ref = src.self_ref;
}

inline void resetFlag02(int* mFlagsEN, ksys::act::Actor* mActor) {
    if (*mFlagsEN & 0x2) {
        *mFlagsEN = *mFlagsEN & ~0x2;
        auto lodState = mActor->getLodState();
        if (lodState) {
            lodState->setFlag14(0x2000000);
        }
    }
}

bool EnemyNormal::handleMessage_(const ksys::Message& msg) {
    void* userData;

    auto type = msg.getType();
    if (type.value == ksys::MessageType(0x80000bf).value && (userData = msg.getUserData())) {
        auto data = static_cast<TBox<ksys::act::BaseProcLink>*>(userData);
        auto recv = &mRecvRequestShareAwn;
        data->lock();
        {
            recv->mBaseProcLink = data->mValue;
        }
        data->unlock();

        recv->mReceived = true;
        recv->copyMessageSource(msg);

        auto links = getEnemyOrNpcNoticedActorLinks(mActor);
        if (links) {
            links->add(mRecvRequestShareAwn.mBaseProcLink, 0x40);
        }
        recv->reset();

        return true;
    }

    if (mRecvEnemyNotice.mReceived || shouldIgnoreNoticeMessages()) {
        return false;
    }

    if (mRecvEnemyNotice.receive(msg)) {
        auto recv = &mRecvEnemyNotice;
        sead::Vector3f center;
        getTerritoryCenterPos(center);
        if (isOutsideTerritory(&recv->mPos, &recv->mBaseProcLink_38[1], 0)) {
            recv->reset();
            return false;
        }
        auto automgr = AutoPlacementMgr::instance();
        if (automgr && automgr->isInNonEnemySearchPlayerArea(recv->mPos, 1)) {
            return false;
        }

        (&mRecvDamageField)->reset();

        if (!mRecvAttackerNotice.mReceived) {
            mTimer_368 = sead::GlobalRandom::instance()->getF32() * 12 + 8;
            auto flag = mFlagsEN;
            if (flag & 0x2) {
                mFlagsEN = flag & ~0x2;
                auto lodState = mActor->getLodState();
                if (lodState) {
                    lodState->resetFlag14(0x2000000);
                }
            }
        }
        return (mRecvEnemyNotice._6c & 2) == 0;
    }

    if (!mRecvAttackerNotice.mReceived && mRecvAttackerNotice.receive(msg)) {
        if (mRecvEnemyNotice.mReceived) {
            return true;
        }
        mTimer_368 = sead::GlobalRandom::instance()->getF32() * 12 + 8;
        (&mRecvDamageField)->reset();
    } else {
        const ksys::res::GParamList* param = mActor->getParam()->getRes().mGParamList;
        auto enemy = (ksys::res::GParamListObjectEnemy*)param->getEnemy();
        float value = *enemy->mLODLostHeightMin;
        if (value == 0) {
            return false;
        }
        if (mRecvDamageField.mReceived) {
            return false;
        }
        auto type = msg.getType().value;
        if (type != ksys::MessageType(0x80000b3).value) {
            return false;
        }
        userData = msg.getUserData();
        if (!userData) {
            return false;
        }
        auto recv = &mRecvDamageField;
        auto data = static_cast<TBox<ksys::act::BaseProcLink>*>(userData);
        data->lock();
        {
            recv->mBaseProcLink = data->mValue;
        }
        data->unlock();
        recv->mReceived = true;
        recv->copyMessageSource(msg);
        if (mRecvEnemyNotice.mReceived) {
            return true;
        }
        if (mRecvAttackerNotice.mReceived) {
            return true;
        }
        mTimer_368 = sead::GlobalRandom::instance()->getF32() * 22 + 18;
    }
    resetFlag02(&mFlagsEN, mActor);
    return true;
}

// NON_MATCHING: Comparison at enemy->_e85 (type unsure, want to check 7th bit of a byte)
bool EnemyNormal::findNoticeTargetCandidate(TargetInfo* info, NoticeResponse* notice) {
    bool ok = true;
    if (!tryFillTargetInfoAnySource(info, NoticeType::Player, notice)) {
        if (auto enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            // u16 t = enemy->_e85;
            if ((enemy->_e84 & 0x8000)) {
                auto link = uking::act::PlayerInfo::getPlayerLinkOrDummy();
                ksys::act::ActorLinkConstDataAccess access;
                ksys::act::acquireActor(link, &access);
                sead::Vector3f pos;
                access.getActorMtx().getTranslation(pos);
                if (!isOutsideTerritory(&pos, link, 0)) {
                    setInfoFromLink(uking::act::PlayerInfo::getPlayerLinkOrDummy(), info);
                    info->mFlags |= 1;
                    return true;
                }
            }
        }
        if (notice->mFlags_8 & 0x8) {
            sead::Vector3f pos;
            auto links = getEnemyOrNpcNoticedActorLinks(mActor);
            mActor->getMtx().getTranslation(pos);
            auto target = links->findNearestByFlags(8, pos);
            if (target->hasProcInCalcState() && (!isOutsideTerritory(&pos, target, 0))) {
                setInfoFromLink(target, info);
                info->mFlags |= 1;
                return true;
            }
        }
        ok = false;
    }
    return ok;
}

bool EnemyNormal::tryChangeToNoticeStateAndResetNoticeMessages(int type) {
    TargetInfo info;

    auto numNoticeTypes = getNumNoticeTypes();
    bool change = false;
    for (int i = 0; i < numNoticeTypes; ++i) {
        NoticeResponse notice;
        notice.mNoticeType = NoticeType::GiveUp;
        notice.mKind = 0;
        notice.mFlags_8 = 0;
        if (type == 1) {
            getNoticeResponseOnChildEnd(&notice, i);
        } else if (type == 0) {
            getNoticeResponse(&notice, i);
        }
        if (notice.mNoticeType == NoticeType::GiveUp) {
            continue;
        }

        if (findNoticeTarget(&info, &notice) || tryGetTargetInfoByType(&info, &notice)) {
            change = true;
            NoticeType ntype = notice.mNoticeType;
            setNoticeTarget(notice.mNoticeType, &info);
            changeToNoticeStateByKind(ntype, &info);
            act::NoticedActorLinks* links;
            if (ntype == NoticeType::None && (links = getEnemyOrNpcNoticedActorLinks(mActor))) {
                links->removeFlagsFromAll(8);
            }
            break;
        }
    }
    if (mTimer_368 <= 0.0) {
        (&mRecvEnemyNotice)->reset();
        (&mRecvDamageField)->reset();
        (&mRecvAttackerNotice)->reset();
    }
    return change;
}

// NON_MATCHING: Register issues
bool EnemyNormal::tryGetTargetInfoByType(TargetInfo* info, NoticeResponse* notice) {
    switch (notice->mNoticeType) {
    case NoticeType::None:
        if (findNoticeTargetCandidate(info, notice)) {
            return true;
        }
        break;
    case NoticeType::Player:
        if (tryFillTargetInfoAnySource(info, NoticeType::Player, notice)) {
            return true;
        }
        break;
    case NoticeType::Sound:
        if (getSoundTargetInfo(info, notice)) {
            return true;
        }
        break;
    case NoticeType::Terror:
        if (findTerrorSource(info, notice)) {
            return true;
        }
        break;
    case NoticeType::Suspicious:
        if (tryFillTargetInfoAnySource(info, NoticeType::Terror, notice)) {
            return true;
        }
        break;
    case NoticeType::Presence: {
        if (mActor->getAwarenessInstance()) {
            ksys::awn::IsEnemyRaceSearchTargetFilter filter(mActor);
            auto worry = mActor->getAwarenessInstance()->mAwarenessWorrySensor;
            ksys::awn::AwarenessSource* item;
            if (worry && (item = worry->mAwareDataList.findNext(&filter))) {
                if (!isOutsideTerritory(&item->mPos, &item->mBaseProcLink, 0)) {
                    info->mBaseProcLink = &item->mBaseProcLink;
                    info->mPos = item->mPos;
                    info->mMtx = item->mMtx;
                    return true;
                }
            }
        }
    } break;
    case NoticeType::ActiveAlly: {
        auto target = findAwarenessTarget(0);
        if (target) {
            info->mBaseProcLink = &target->mBaseProcLink;
            info->mPos = target->mPos;
            info->mMtx = target->mMtx;
            return true;
        }
    } break;
    case NoticeType::UnwellAlly:
        if (tryGetAwarenessTargetInfo(info)) {
            return true;
        }
        break;
    case NoticeType::Attack:
        if (tryGetAttackerTargetInfoMaybe(info)) {
            return true;
        }
        break;
    case NoticeType::GiveUp:
        break;
    }
    return false;
}

void EnemyNormal::changeToGiveUp() {
    if (isCurrentChild(playerDiscovered)) {
        mFlagsEN |= 0x8;
    }
    (&mRecvEnemyNotice)->reset();

    updateAttackerNoticeAndLod();

    mBaseProcLink_50.reset();
    resetAwarenessRange();

    mTimer_364 = 0.0;

    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f center;
    sead::Vector3f mesh_pos;
    getTerritoryCenterPos(center);

    if (auto enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        if (enemy->_e84 & 0x4000000) {
            auto item = mActor->getNavMeshCharacter();
            if (item && item->findClosestNavMeshFace(15.0, mesh_pos, center).isValid()) {
                center = mesh_pos;
            }
        }
    }
    pack.addVec3(center, "TargetPos", -1);
    changeChild(givingUp, &pack);
}

void EnemyNormal::changeToPlayerFound(TargetInfo* info) {
    if (isCurrentChild(playerDiscovered)) {  // Player discovered
        ksys::act::BaseProcLink* link = info->mBaseProcLink;
        ksys::act::BaseProcLink* target = getEnemyTargetLinkOrEmpty(mActor);
        if (*link == *target) {
            return;
        }
    }
    auto actor = mActor;
    mFlagsEN = mFlagsEN & ~0x8;
    auto links = getEnemyOrNpcNoticedActorLinks(actor);
    if (links) {
        links->removeFlagsFromAll(4);
    }
    mFlagsEN = mFlagsEN & ~0x4;
    mSubTerritoryArea = 0.0;
    int time = mTimeMin;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    mAction = false;
    mTime = time;

    mBaseProcLink_50.reset();
    mTimer_364 = 0.0;
    resetAwarenessRange();
    mTimer_36c = 10.0;

    ksys::act::ai::InlineParamPack pack;

    pack.addActor(*info->mBaseProcLink, "TargetActor", -1);
    pack.addVec3(info->mPos, "TargetPos", -1);
    pack.addBool(info->mFlags & 1, "ForceNotice", -1);
    changeChild(playerDiscovered, &pack);  // Player founds
    if (mActor->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::_2000000)) {
        recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
    }
}

void EnemyNormal::getNoticeResponseOnChildEnd(NoticeResponse* notice, int index) {
    NoticeType type = getNoticeType(index);
    if (type == NoticeType::Suspicious) {
        if (*mIsMindDoubtTarget_s == false) {
            notice->mNoticeType = NoticeType::GiveUp;
            return;
        }
        if (isCurrentChild(suspiciousPerson)) {  // Suspicious person spotted
            notice->mNoticeType = NoticeType::GiveUp;
            return;
        }
    } else if ((type == NoticeType::ActiveAlly || type == NoticeType::UnwellAlly) &&
               0.0 < mTimer_368) {
        notice->mNoticeType = NoticeType::GiveUp;
        return;
    }
    if (isCurrentChild(playerDiscovered) ||  // Player discovered
        isCurrentChild(angerReaction) ||     // anger
        isCurrentChild(lostSightOf) ||       // Losing sight of
        isCurrentChild(awareOfAPresence) ||  // notice a sign (aware)
        isCurrentChild(attackReaction) ||    // attack reaction
        isCurrentChild(activeAlly) ||        // Ally spotted while on the move
        isCurrentChild(unwellAlly) ||        // Found a sick friend
        isCurrentChild(threatDetection)) {   // threat sensing
        notice->mNoticeType = NoticeType::GiveUp;
        return;
    }

    if (!isCurrentChild(noticingASound) ||  // Notice the sound
        ((type == NoticeType::None || type == NoticeType::Player ||
          type == NoticeType::Suspicious))) {
        notice->mNoticeType = type;
        notice->mFlags_8 |= 1;
        return;
    }
    notice->mNoticeType = NoticeType::GiveUp;
    return;
}

// NON_MATCHING: float math and if statements
bool EnemyNormal::isInTerritory(sead::Vector3f* pos, ksys::act::BaseProcLink* link) {
    float area;
    sead::Vector3f center;
    getTerritoryCenterPos(center);
    if (!link->hasProc()) {
        area = *mTerritoryArea;
    } else {
        if (isNPCProfile(link)) {
            area = *mNpcTerritoryArea_s;
        } else if (!isPlayerProfile(link) && !isNotLivingCreature(link)) {
            area = *mNoPlayerTerritoryArea_s;
        } else {
            area = *mTerritoryArea + mSubTerritoryArea;
        }
    }
    auto ok = link->hasProc();
    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(link, &access);
    auto mtx = access.getActorMtx();
    float height = *mTerritoryHeight_s;
    if (height > 0.0) {
        float dy = center.y - pos->y;
        if (dy > 0.0) {
            dy = -dy;
        }
        if (dy <= height) {
            dy = center.y - mtx.m[1][3];
            if (dy > 0.0) {
                dy = -dy;
            }
            if (dy > height) {
                return false;
            }
        } else {
            return false;
        }
    }
    float dx = center.x - pos->x;
    float dz = center.z - pos->z;
    if ((dx * dx + dz * dz < area * area) &&
        (!ok || (dx = center.x - mtx.m[0][3], dz = center.y - mtx.m[2][3],
                 dx * dx + dz * dz < area * area))) {
        auto automgr = AutoPlacementMgr::instance();
        if (!automgr) {
            return true;
        }
        sead::Vector3f loc;
        loc = mActor->getMtx().getTranslation();
        if (!automgr->isInNonEnemySearchPlayerArea(loc, 1)) {
            if (!automgr->isInNonEnemySearchPlayerArea(*pos, 1)) {
                return true;
            }
        }
    }
    return false;
}

// NON_MATCHING: if statements on (type/max_dist) and (flags & 1)
ksys::awn::AwarenessSource*
EnemyNormal::findAwarenessInstanceForNotice(bool state, ksys::awn::AwarenessFilter* filter,
                                            int type, u32 flags) {
    ksys::awn::AwarenessSource* item;
    auto actor = mActor;
    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);

    if (uking::AutoPlacementMgr::instance() &&
        uking::AutoPlacementMgr::instance()->isInNonEnemySearchPlayerArea(pos, true)) {
        return nullptr;
    }
    auto aware = actor->getAwarenessInstance();
    if (!aware) {
        return nullptr;
    }
    if ((flags & 1) != 0) {
        if (aware->_300 == 0) {
            return nullptr;
        }
        if (!(item = findAwarenessEntryInTerritory(aware, filter, type))) {
            return nullptr;
        }
    } else {
        bool outside = true;
        while (outside) {
            if (!(item = aware->mAwareDataList.findNext(filter))) {
                return nullptr;
            }
            outside = isOutsideTerritory(&item->mPos, &item->mBaseProcLink, 0);
        }
    }
    if (type != 1) {
        float max_dist;
        if (type == 2) {
            max_dist = *mCloseRangeTerritoryArea_s;
        } else {
            max_dist = *mShortRangeTerritoryArea_s;
        }
        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(&item->mBaseProcLink, &access);
        auto mtx = access.getActorMtx();
        float dx = mtx.m[0][3];
        float dz = mtx.m[2][3];
        float x0 = mActor->getMtx().m[0][3];
        float z0 = mActor->getMtx().m[2][3];
        dx -= x0;
        dz -= z0;
        float dist = sqrt(dx * dx + dz * dz);
        if (dist > max_dist) {
            return nullptr;
        }
    }

    getTerritoryCenterPos(pos);
    if (item->_a0 != 0) {
        if (state) {
            return item;
        }
        if (!isOutsideTerritory(&item->mPos, &item->mBaseProcLink, 0)) {
            return item;
        }
    }
    return nullptr;
}

void EnemyNormal::changeToSuspiciousPersonFound(TargetInfo* info) {
    mFlagsEN = mFlagsEN & ~0x8;
    int time = mTimeMin;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    mAction = false;
    mTime = time;

    mBaseProcLink_50.reset();

    mTimer_364 = 0.0;
    resetAwarenessRange();
    mTimer_36c = 10.0;

    ksys::act::ai::InlineParamPack pack;

    pack.addActor(*info->mBaseProcLink, "TargetActor", -1);
    pack.addVec3(info->mPos, "TargetPos", -1);
    pack.addBool(info->mFlags & 1, "ForceNotice", -1);
    changeChild(suspiciousPerson, &pack);  // Suspicious person spotted
    if (mActor->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::_2000000)) {
        recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
    }
}

void EnemyNormal::changeToUnwellAllyFound(TargetInfo* info) {
    mFlagsEN &= ~0x8;

    (&mRecvEnemyNotice)->reset();  // Needs vtable, base object bypasses this

    updateAttackerNoticeAndLod();

    resetAwarenessRange();
    (&mRecvDamageField)->reset();
    mBaseProcLink_50.reset();

    ksys::act::ai::InlineParamPack pack;

    pack.addActor(*info->mBaseProcLink, "TargetActor", -1);
    pack.addVec3(info->mPos, "TargetPos", -1);
    changeChild(unwellAlly, &pack);  // Found a sick friend
    recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
}

void EnemyNormal::changeToActiveAllyFound(TargetInfo* info) {
    mFlagsEN &= ~0x8;

    (&mRecvEnemyNotice)->reset();  // Needs vtable, base object bypasses this

    updateAttackerNoticeAndLod();

    resetAwarenessRange();
    mBaseProcLink_50.reset();

    ksys::act::ai::InlineParamPack pack;

    pack.addVec3(info->mPos, "TargetPos", -1);
    pack.addActor(*info->mBaseProcLink, "TargetActor", -1);
    changeChild(activeAlly, &pack);  // Ally spotted while on the move
    recordNoticePosAndNotifyLinkedActorsIfNearHome(info->mPos);
    auto links = getEnemyOrNpcNoticedActorLinks(mActor);
    if (links) {
        links->add(*info->mBaseProcLink, 0x20);
    }
}

// NON_MATCHING: Memory buffer into filter, maybe? Or individual stack filters?
[[gnu::noinline]] ksys::awn::AwarenessSource*
EnemyNormal::findAwarenessSourceForNoticeKind(bool state, NoticeType type, int value, u16* flags) {
    ksys::awn::AwarenessFilter* filter;
    u32 some_flags = *flags >> 6 & 1;

    if ((*flags & 0x30) == 0) {
        if (isCurrentChild(attackReaction)) {  // Attack reaction
            filter = new ksys::awn::IsEnemyRaceSearchTargetFilter(mActor);
        } else {
            filter = new ksys::awn::IsPlayerOrWolfLinkActorFilter(mActor);
        }
    } else {
        if (type != NoticeType::Sound) {
            return nullptr;
        }
        filter = new ksys::awn::IsNpcActorWithOptionalFlagsFilter();
    }
    auto item = findAwarenessInstanceForNotice(state, filter, value, some_flags);
    return item;
}

// NON_MATCHING: Register swap
ksys::awn::AwarenessSource* EnemyNormal::findAwarenessTarget(ksys::act::BaseProcLink* link) {
    ksys::awn::IsFlaggedEnemyActorFilter flaggedFilter;
    ksys::awn::IsSameActorLinkAsFilterTargetFilter sameFilter;

    ksys::awn::AwarenessSource* item;
    ksys::awn::AwarenessFilter* filter_ptr;

    sameFilter.mBaseProcLink.reset();
    if (!link) {
        filter_ptr = &flaggedFilter;
        flaggedFilter.mNoticedActorLinks = getEnemyOrNpcNoticedActorLinks(mActor);
    } else {
        filter_ptr = &sameFilter;
        sameFilter.mBaseProcLink = *link;
    }

    auto aware = mActor->getAwarenessInstance();
    if (aware) {
        if (aware->mAwarenessSightSensor &&
            (item = aware->mAwarenessSightSensor->mAwareDataList.findNext(filter_ptr)) &&
            !isOutsideTerritory(&item->mPos, &item->mBaseProcLink, 0)) {
            return item;
        }
        filter_ptr->_8 = -1;  // reset the filter
        if (aware->mAwarenessHearingSensor &&
            (!(item = aware->mAwarenessHearingSensor->mAwareDataList.findNext(filter_ptr)) ||
             (item->mPressBreak < 5.0 &&
              !isOutsideTerritory(&item->mPos, &item->mBaseProcLink, 0)))) {
            return item;
        }
    }
    item = nullptr;
    return item;
}

void EnemyNormal::changeToAnger() {
    mFlagsEN = mFlagsEN & ~0x8;
    int time = mTimeMin;
    if (mTimeMax - mTimeMin != 0) {
        time += (int)sead::GlobalRandom::instance()->getU32(mTimeMax - mTimeMin);
    }
    mTime = time;
    mAction = false;

    (&mRecvEnemyNotice)->reset();  // Needs vtable, base object bypasses this

    updateAttackerNoticeAndLod();

    mBaseProcLink_50.reset();
    auto aware = mActor->getAwarenessInstance();
    if (aware) {
        aware->setSensorRangeScaleAll(1);
    }
    ksys::act::ai::InlineParamPack pack;
    auto pos = getEnemyTargetPos(mActor);
    pack.addVec3(*pos, "TargetPos", -1);
    changeChild(angerReaction, &pack);  // Anger
}

bool EnemyNormal::findAttackReactionTarget(TargetInfo* info, NoticeResponse* notice) {
    auto actor = mActor;
    if (isDamageReactionBlockingCombatMaybe(actor) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1)) {
        if (isOutsideTerritory(uking::act::getPlayerPosition(),
                               uking::act::PlayerInfo::getPlayerLinkOrDummy(), 0)) {
            return false;
        }
        if (isOutsideTerritory(getEnemyTargetPos(mActor), getEnemyTargetLinkOrEmpty(mActor), 0)) {
            return false;
        }

        if (auto enemy = sead::DynamicCast<uking::act::Enemy>(actor)) {
            auto info_src = &enemy->mEnemyTargetInfo;
            if (info_src &&                                    //
                ((mFlagsEN >> 3 & 1) == 0 ||                   //
                 isPlayerProfile(&info_src->mBaseProcLink) ||  //
                 isNotLivingCreature(&info_src->mBaseProcLink))) {
                fillAttackReactionTargetInfo(info, info_src);
                return true;
            }
        }
    }
    return false;
}

// NON_MATCHING: Issues with the filter, possibly has arguments
bool EnemyNormal::findNoticeableSound(TargetInfo* info, NoticeResponse* notice) {
    ksys::awn::AwarenessHearingSensor* hearing;
    if (mActor->getAwarenessInstance() &&
        (hearing = mActor->getAwarenessInstance()->mAwarenessHearingSensor) &&
        hearing->mAwareDataList.size()) {
        ksys::awn::IsEnemySearchTargetFilter filter;
        filter.mBaseProc = mActor;
        filter.mBaseProcLink = &mBaseProcLink_50;
        u8 bval = 0;
        if (0 > *mPlayerSoundSealRefCount_a || 0.0 < mTimer_364) {
            bval = 1;
        } else {
            bval = 0;
        }
        u16 flags = notice->mFlags_8;

        filter.mFlags = bval |                       //
                        ((u8)(flags >> 3) & 0x20) |  //
                        ((u8)(flags >> 4) & 0x08) |  //
                        ((u8)(flags >> 7) & 0x04) |  //
                        ((u8)(flags >> 6) & 0x10);

        auto item = hearing->mAwareDataList.findNext(&filter);  // awareness source
        if (item) {
            auto target = getEnemyTargetLink(mActor);
            if (!target || !target->hasProc() || target != &item->mBaseProcLink) {
                if (!isOutsideTerritory(&item->mPos, &item->mBaseProcLink, 0) &&
                    isValidSoundPos(item->mPos)) {
                    auto links = getEnemyOrNpcNoticedActorLinks(mActor);
                    target = &item->mBaseProcLink;
                    if (item->AwarenessSource::testFlag(1) ||         //
                        ((notice->mFlags_8 >> 0xb & 1) ||             //
                         !links ||                                    //
                         !links->hasLinkWithFlags(*target, 4, false)  //
                         )) {
                        info->mBaseProcLink = target;
                        info->mPos = item->mPos;
                        info->mMtx = item->mMtx;
                        return true;
                    }
                }
            }
        }
        // filter dtor
    }

    return false;
}
bool EnemyNormal::addNoticedSoundSourceLink() {
    TargetInfo info;
    NoticeResponse notice;
    notice.mNoticeType = NoticeType::GiveUp;
    notice.mKind = 0;
    notice.mFlags_8 = 0x800;
    bool ok = false;
    if (findNoticeableSound(&info, &notice)) {
        info.mMtx.getTranslation(mEnemyTargetPos);
        mBaseProcLink_50 = *info.mBaseProcLink;
        auto profile = isPlayerProfile(&mBaseProcLink_50);
        uking::act::NoticedActorLinks* links;
        if (!profile && (links = getEnemyOrNpcNoticedActorLinks(mActor))) {
            links->add(mBaseProcLink_50, 4);
        }
        auto link = info.mBaseProcLink;
        auto actor = mActor;
        mSendEnemyNotice.mLock.lock();
        {
            if (!link) {
                mSendEnemyNotice.mBaseProcLink_1.reset();
            } else {
                mSendEnemyNotice.mBaseProcLink_1 = *link;
            }
            mSendEnemyNotice.mBaseProcLink_2.acquire(actor, false);
            mSendEnemyNotice.mFlags1 = 1;
            mSendEnemyNotice.mFlags2 = 1;
            mSendEnemyNotice.mPos = info.mPos;
            mSendEnemyNotice._4c = false;
        }
        mSendEnemyNotice.mLock.unlock();
        notifyNearbyAwarenessSources(true);
        ok = true;
    }
    return ok;
}
// NON_MATHCING: Stack? issues
bool EnemyNormal::tryNoticePlayerAndChangeToPlayerFound(bool state) {
    ksys::act::BaseProcLink* link;
    auto actor = mActor;
    u16 flags = 0;
    auto source = findAwarenessSourceForNoticeKind(state, NoticeType::None, 0, &flags);
    if (!source) {
        return false;
    }
    TargetInfo info;
    int _a0;
    link = &source->mBaseProcLink;
    setEnemyTarget(actor, link, &source->mMtx, 0);
    info.mFlags = 0;
    info.mBaseProcLink = link;
    info.mPos = source->mPos;
    info.mMtx = source->mMtx;
    changeToPlayerFound(&info);
    if ((actor->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::_2000000))) {
        mFlagsEN &= ~1;
    } else {
        mFlagsEN |= 1;
        _a0 = source->_a0;
        mSendEnemyNotice.mLock.lock();
        {
            mSendEnemyNotice.mBaseProcLink_1 = *link;
            mSendEnemyNotice.mBaseProcLink_2.acquire(actor, false);
            mSendEnemyNotice.mFlags1 = 0;
            mSendEnemyNotice.mFlags2 = _a0;
            mSendEnemyNotice.mPos = source->mPos;
            mSendEnemyNotice._4c = false;
        }
        mSendEnemyNotice.mLock.unlock();
        notifyNearbyAwarenessSources(true);
    }
    return true;
}

void EnemyNormal::notifyNearbyAwarenessSources(bool enabled) {
    float spreadDist;
    spreadDist = *mSpeadDist2_s;
    if (enabled) {
        spreadDist = *mSpreadDist_s;
    }
    auto aware = mActor->getAwarenessInstance();
    if (aware) {
        ksys::awn::IsEnemyOrAwarenessSearchTargetFilter filter;
        auto item = aware->mAwareDataList.findNext(&filter);
        if (item) {
            do {
                if (item->mPressBreak < spreadDist) {
                    ksys::act::ActorLinkConstDataAccess access;
                    ksys::act::acquireActor(&item->mBaseProcLink, &access);
                    auto msgId = access.getMessageTransceiverId();
                    mSendEnemyNotice.sendMessage(msgId, 1);
                }
                item = aware->mAwareDataList.findNext(&filter);
            } while (item);
        }
    }
    if (enabled) {
        sead::Vector3f pos;
        mActor->getHomePos(pos);
        float dx = mActor->getMtx().m[0][3];
        float dz = mActor->getMtx().m[2][3];
        dx = pos.x - dx;
        dz = pos.z - dz;
        float dist = sqrt(dx * dx + dz * dz);
        if (dist < spreadDist) {
            sendMessageToLinkedActorsByTag(mActor, &mSendEnemyNotice, mFortressTag_s.cstr());
        }
    }
}

void EnemyNormal::setNoticeTarget(NoticeType type, TargetInfo* info) {
    switch (type) {
    case NoticeType::None:
    case NoticeType::Player:
        setEnemyTarget(mActor, info->mBaseProcLink, &info->mMtx, 0);
        break;
    case NoticeType::Sound:
        mBaseProcLink_50 = *info->mBaseProcLink;
        mEnemyTargetPos = info->mPos;
        break;
    case NoticeType::Terror:
        break;
    case NoticeType::Suspicious: {
        setEnemyTarget(mActor, info->mBaseProcLink, &info->mMtx, 0);
        auto links = getEnemyOrNpcNoticedActorLinks(mActor);
        if (links) {
            links->add(*info->mBaseProcLink, 8);
        }
    } break;
    case NoticeType::Presence:
        break;
    case NoticeType::ActiveAlly:
    case NoticeType::UnwellAlly:
        mBaseProcLink_390 = *info->mBaseProcLink;
        mAllyPos = info->mPos;
        break;
    case NoticeType::Attack:
        if (info->mFlags & 0x2) {
            if (auto enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
                auto link = info->mBaseProcLink;
                auto target = &enemy->mEnemyTargetInfo.mBaseProcLink;
                uking::act::setWithArrowCorrection(target, link, &info->mMtx);
                enemy->mEnemyTargetInfo._5c = 1;
            }
        }
        break;
    case NoticeType::GiveUp:
        break;
    }
}

void EnemyNormal::getNextStateOnChildEnd(EnemyNormalState* state) {
    if (isCurrentChild(playerDiscovered) ||  // Player discovered
        isCurrentChild(suspiciousPerson)) {  // Suspicious person discovered
        auto target = getEnemyTargetLink(mActor);
        EnemyState ntype = EnemyState::Waiting;
        if (!target || !target->hasProc() || !isLinkedNpcFlagBit2000Set(target)) {
            auto child = getCurrentChild();
            if (child->isFinished()) {
                ntype = EnemyState::Searching;
            }
        } else {
            ntype = EnemyState::Searching;
        }
        state->mState = ntype;
        state->mFlags |= 2;
    } else if (isCurrentChild(noticingASound)) {  // Notice the sound
        state->mState = EnemyState::Waiting;
    } else if (isCurrentChild(activeAlly)) {  // Found friends while on the move
        state->mState = EnemyState::Waiting;
    } else if (isCurrentChild(givingUp)) {  // Giving Up
        state->mState = EnemyState::Normal;
    } else {
        if (!isWaiting()) {
            state->mState = EnemyState::Searching;
        }
    }
}

// NON_MATCHING: flags and if statements
bool EnemyNormal::tryGetCurrentTargetInfoByKind(TargetInfo* info, NoticeType type,
                                                NoticeResponse* notice) {
    bool ok = false;
    if (mRecvEnemyNotice._58 == 0 && mRecvEnemyNotice._5c == 2 && mTimer_368 <= 0.0) {
        auto link = &mRecvEnemyNotice.mBaseProcLink;
        if (type == NoticeType::Terror) {
            if (!isPlayerDisguisedAsActorTeam(mActor, link) || mRecvEnemyNotice._6c) {
                return false;
            }
            ok = false;
        } else if (type == NoticeType::Sound) {
            ok = isPlayerProfile(link);
        } else if (type != NoticeType::Player) {
            return 0;
        } else {
            if (isPlayerProfile(link)) {
                return false;
            }
            if (mRecvEnemyNotice._6c & 1) {
                ok = true;
            } else {
                ok = !isPlayerDisguisedAsActorTeam(mActor, link);
            }
        }
        if (!ok) {
            {
                info->mBaseProcLink = link;
                info->mPos = mRecvEnemyNotice.mPos;
                ksys::act::ActorLinkConstDataAccess access;
                ksys::act::acquireActor(link, &access);
                info->mMtx = access.getActorMtx();
            }
            u8 t = (u8)notice->mFlags_8 & 0xf;
            if ((t & 0x5) == 0) {
                info->mFlags &= ~1;
            } else {
                info->mFlags |= 1;
            }
            return true;
        }
    }
    return false;
}

// NON_MATCHING: if compares
void EnemyNormal::notifyAwarenessSourcesInRange() {
    auto actor = mActor;
    auto speed = actor->getVelocity().length();
    if (FLT_EPSILON >= speed && speed <= -FLT_EPSILON) {
        auto aware = mActor->getAwarenessInstance();
        if (aware) {
            sead::Vector3f v;
            actor->getHomePos(v);  // Why is this called?
            ksys::awn::IsPressBreakByEnNpcActorFilter filter;
            ksys::act::ActorLinkConstDataAccess access;
            auto item = aware->mAwareDataList.findNext(&filter);
            while (item && item->mPressBreak < *mPressBreakObject_s) {
                ksys::act::acquireActor(&item->mBaseProcLink, &access);
                auto msgId = access.getMessageTransceiverId();
                actor->sendMessage(*msgId, ksys::MessageType(0x80000be), 0, 1);
                item = aware->mAwareDataList.findNext(&filter);
            }
        }
    }
}

// NON_MATCHING: flags at bottom
bool EnemyNormal::fillTargetInfoFromEnemyTarget(TargetInfo* info, NoticeType type,
                                                NoticeResponse* notice) {
    if (!hasEnemyTarget(mActor)) {
        return false;
    }
    if (isOutsideTerritory(getEnemyTargetPos(mActor), getEnemyTargetLinkOrEmpty(mActor), 0)) {
        return false;
    }
    auto target = getEnemyTargetLink(mActor);
    if (isValidTargetCandidate(type, target, &notice->mFlags_8)) {
        info->mBaseProcLink = target;
        {
            ksys::act::ActorLinkConstDataAccess access;
            ksys::act::acquireActor(target, &access);
            access.getActorMtx().getTranslation(info->mPos);
            info->mMtx = access.getActorMtx();
        }

        if ((*(u8*)&notice->mFlags_8 >> 2) == 0) {
            info->mFlags &= ~1;
        } else {
            info->mFlags |= 1;
        }
        return true;
    }
    return false;
}

void EnemyNormal::changeToNoticeStateByKind(NoticeType type, TargetInfo* info) {
    onNoticeTargetSet(type, info);
    switch (type) {
    case NoticeType::None:
    case NoticeType::Player:
        changeToPlayerFound(info);
        break;
    case NoticeType::Sound:
        changeToSoundNoticeState(info);
        break;
    case NoticeType::Terror:
        changeToTerrorNotice(info);
        break;
    case NoticeType::Suspicious:
        changeToSuspiciousPersonFound(info);
        break;
    case NoticeType::Presence:
        changeToPresenceNotice(info);
        break;
    case NoticeType::ActiveAlly:
        changeToActiveAllyFound(info);
        break;
    case NoticeType::UnwellAlly:
        changeToUnwellAllyFound(info);
        break;
    case NoticeType::Attack:
        changeToAttackReaction(info);
        break;
    case NoticeType::GiveUp:
        break;
    }
}

void EnemyNormal::getNextStateOnChildChangeable(EnemyNormalState* state) {
    if (isCurrentChild(playerDiscovered) ||  // Player Discovered
        isCurrentChild(suspiciousPerson)) {  // Suspicious person discovered
        if (isOutsideTerritory(getEnemyTargetPos(mActor), getEnemyTargetLinkOrEmpty(mActor), 1)) {
            auto link = getEnemyTargetLink(mActor);
            if (link && isPlayerProfile(link)) {
                state->mFlags |= 2;
            }
            state->mState = EnemyState::HasTarget;
        }
    } else if (isCurrentChild(noticingASound)) {  // Notice the Sound
        if (*mSoundLostTimer_s < 0) {
            return;
        }
        if (mSoundLostTimer_358 <= FLT_EPSILON) {
            state->mState = EnemyState::Waiting;
        }
    }
}
// NON_MATCHING: probably block ordering
bool EnemyNormal::isValidTargetCandidate(NoticeType type, ksys::act::BaseProcLink* target,
                                         u16* flags) {
    if (target == nullptr) {
        return false;
    }

    if (type == NoticeType::Player) {
        if (isPlayerProfile(target)) {
            if ((*flags & 0x8) == 0) {
                return !isPlayerDisguisedAsActorTeam(mActor, target);
            }
            return true;
        }
        return false;
    } else if (type == NoticeType::Terror) {
        return isPlayerDisguisedAsActorTeam(mActor, target);
    } else {
        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(target, &access);

        if (*flags & 0x10) {
            if (!uking::act::NPC::hasConfrontAI(access)) {
                return false;
            }
        }
        if (*flags & 0x20 && (!isNPCProfile(access) || uking::act::NPC::isFlagBit2000Set(access))) {
            return false;
        }
        return !isPlayerProfile(target);
    }
}

// NON_MATHCING: filter section register mismatch
bool EnemyNormal::findTerrorSource(TargetInfo* info, NoticeResponse* notice) {
    ksys::awn::AwarenessSource* item = nullptr;
    auto aware = mActor->getAwarenessInstance();
    if (aware) {
        if (((notice->mFlags_8) & 0x1000) == 0) {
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
                item = aware->mAwarenessTerrorSensor->mAwareDataList.findNext(&filter);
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

bool EnemyNormal::getSoundTargetInfo(TargetInfo* info, NoticeResponse* notice) {
    if (!findNoticeableSound(info, notice)) {
        if (mTimer_368 > 0.0 || !mRecvEnemyNotice.mReceived || mRecvEnemyNotice._58 != 1) {
            return false;
        }
        auto links = getEnemyOrNpcNoticedActorLinks(mActor);
        ksys::act::BaseProcLink* link = &mRecvEnemyNotice.mBaseProcLink_38[0];
        if (links && links->hasLinkWithFlags(*link, 4, 0)) {
            return false;
        }
        info->mBaseProcLink = link;
        info->mPos = mRecvEnemyNotice.mPos;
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

void EnemyNormal::applyNextStateFlags(EnemyNormalState* state) {
    uking::act::NoticedActorLinks* links;
    if ((links = getEnemyOrNpcNoticedActorLinks(mActor))) {
        removeNoticedActorLinkFlagsFromAll(links, 8);
    }
    u8* flags = &state->mFlags;
    if (*flags & 1) {
        mFlagsEN |= 4;
        if (*mTerritoryArea > 2 * *mSubsTerritoryArea_s) {
            mSubTerritoryArea = -*mSubsTerritoryArea_s;
        } else {
            mSubTerritoryArea = *mTerritoryArea * -0.5;
        }
        flags = &state->mFlags;
    }
    if (*flags & 2) {
        (&mRecvEnemyNotice)->reset();

        updateAttackerNoticeAndLod();
    }
}

bool EnemyNormal::isWaiting() {
    return isCurrentChild(standBy);  // Waiting / Stand by
}

bool EnemyNormal::isGivingUpOrLost() {
    // Giving Up / Resignation OR Lost
    return isCurrentChild(givingUp) || isCurrentChild(lostSightOf);
}

bool EnemyNormal::isInNoticeState() {
    // Resignation || Noticing a Sound || Found Friends while on the move || Found a Sick
    // Friend
    // || Sensing Threat
    return isCurrentChild(givingUp) || isCurrentChild(noticingASound) ||
           isCurrentChild(activeAlly) || isCurrentChild(unwellAlly) ||
           isCurrentChild(threatDetection);
}

bool EnemyNormal::shouldIgnoreNoticeMessages() {
    // Player Discovered || Resignation
    return isCurrentChild(playerDiscovered) || isCurrentChild(givingUp);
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
    changeChild(threatDetection, &pack);  // Threat Sensing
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
    changeChild(noticingASound, &pack);  // Noticing a sound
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
    changeChild(awareOfAPresence, &pack);  // Notice a sign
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
    changeChild(standBy, &pack);  // stand-by
}

bool EnemyNormal::tryFillTargetInfoAnySource(TargetInfo* info, NoticeType type,
                                             NoticeResponse* notice) {
    if (!fillTargetInfoFromEnemyTarget(info, type, notice)) {
        if ((notice->mFlags_8 & 2) != 0) {
            return false;
        }
        auto aware = findAwarenessSourceForNoticeKind(isInNoticeState(), type, notice->mKind,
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

inline void EnemyNormal::updateAttackerNoticeAndLod() {
    if (mRecvAttackerNotice.mReceived == false && (mFlagsEN & 2) == 0) {
        mFlagsEN |= 2;
        auto lodState = mActor->getLodState();
        if (lodState) {
            lodState->setFlag14(0x2000000);
        }
    }
}

void EnemyNormal::changeToLost() {
    if (isCurrentChild(playerDiscovered)) {  // Player discovered
        mFlagsEN |= 8;
    }
    (&mRecvEnemyNotice)->reset();  // Needs vtable, base object bypasses this

    updateAttackerNoticeAndLod();

    resetAwarenessRange();
    mBaseProcLink_50.reset();
    mTimer_364 = 50.0;
    changeChild(lostSightOf, nullptr);  // Losing sight of
}

// NON_MATHCING: Needs DamageMgr and vtable functions
[[gnu::noinline]] void EnemyNormal::updateTimersAndFlags() {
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

bool EnemyNormal::overrideNextState(EnemyNormalState* notice) {
    return false;
}

bool EnemyNormal::isValidSoundPos(sead::Vector3f& pos) {
    return true;
}

void EnemyNormal::getTerritoryCenterPos(sead::Vector3f& pos) {
    return mActor->getHomePos(pos);
}

int EnemyNormal::getNumNoticeTypes() {
    return 9;
}

bool EnemyNormal::findNoticeTarget(TargetInfo* info, NoticeResponse* notice) {
    return false;
}

void EnemyNormal::onNoticeTargetSet(NoticeType type, TargetInfo* info) {}

void EnemyNormal::updateNoticedSoundSource() {
    addNoticedSoundSourceLink();
}

// Where does the NoticeTypes actually go
NoticeType EnemyNormal::getNoticeType(int index) {
    constexpr NoticeType NoticeTypes[] = {
        static_cast<NoticeType>(0), static_cast<NoticeType>(1), static_cast<NoticeType>(2),
        static_cast<NoticeType>(3), static_cast<NoticeType>(4), static_cast<NoticeType>(5),
        static_cast<NoticeType>(6), static_cast<NoticeType>(7), static_cast<NoticeType>(8),
        static_cast<NoticeType>(9),
    };
    //                                    2, 3, 4, 5, 6, 7, 8, 9};

    return NoticeTypes[index];
}

ksys::awn::AwarenessSource*
EnemyNormal::findAwarenessEntryInTerritory(ksys::act::AwarenessInstance* aware,
                                           ksys::awn::AwarenessFilter* filter, int type) {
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
    changeChild(attackReaction, &pack);  // attack reaction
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

[[gnu::noinline]] void EnemyNormal::fillAttackReactionTargetInfo(TargetInfo* info,
                                                                 act::EnemyTargetInfo* src) {
    info->mMtx = src->mMtx;
    if (!src->_5d) {
        src->mMtx.getTranslation(info->mPos);
    } else {
        float sx = 0, sy = 0, sz = 0;

        sead::Vector3f src_pos, actor_pos;
        auto actor = mActor;
        // auto mtx = actor->getMtx();
        sx = src->mPos.x;
        sy = src->mPos.y;
        sz = src->mPos.z;
        actor->getMtx().getTranslation(actor_pos);
        if (sx == 0.0 && sz == 0.0) {
            src->mMtx.getBase(src_pos, 2);
            src_pos.normalize();
            if (src_pos.x != 0.0 || src_pos.z != 0.0) {
                info->mPos.setScaleAdd(-20, src_pos, actor_pos);
            } else {
                actor = mActor;
                info->mPos.setMul(actor->getMtx(), sead::Vector3f{0, 0, 20.0});
            }

        } else {
            src_pos.set(sx, src->mPos.y, sz);
            float len = src->mPos.length();
            if (len > 0) {
                float inv_len = 1 / len;
                src_pos = src_pos * inv_len;
            }
            float len2 = fmax(20.0, len + len);

            info->mPos.setScaleAdd(-len2, src_pos, actor_pos);
        }
    }
    info->mBaseProcLink = &src->mBaseProcLink;
}

bool EnemyNormal::findInitialTarget(TargetInfo* info, NoticeResponse* notice) {
    uking::act::Enemy* enemy;
    if (!(enemy = sead::DynamicCast<uking::act::Enemy>(mActor))) {
        return false;
    }

    if (enemy->getActorFlags2().isOff(ksys::act::Actor::ActorFlag2::_2000000) ||
        !fillTargetInfoFromEnemyTarget(info, NoticeType::Player, notice)) {
        if (isDamageReactionBlockingCombatMaybe(mActor) ||
            testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) ||
            testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4) ||
            testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1)) {
            auto state = isInNoticeState();
            ksys::awn::AwarenessSource* source;
            if ((source = findAwarenessSourceForNoticeKind(state, NoticeType::Player, notice->mKind,
                                                           &notice->mFlags_8))) {
                info->mBaseProcLink = &source->mBaseProcLink;
                info->mPos = source->mPos;
                info->mMtx = source->mMtx;
                info->mFlags |= 1;
                return true;
            }
            auto target_info = &enemy->mEnemyTargetInfo;
            if (!isPlayerProfile(&target_info->mBaseProcLink) &&
                !isNotLivingCreature(&target_info->mBaseProcLink) &&
                target_info->mBaseProcLink.hasProc()) {
                return false;
            }
            auto links = getEnemyOrNpcNoticedActorLinks(mActor);
            auto player = uking::act::PlayerInfo::getPlayerLinkOrDummy();
            if (links) {
                if (!links->hasLinkWithFlags(*player, 8, false)) {
                    return false;
                }
                setInfoFromLink(player, info);
                info->mFlags |= 1;
                return true;
            }
        }
    } else {
        info->mFlags |= 1;
        return true;
    }

    return false;
}

void MessageReceiverAttackerNotice::resetPayload() {}

void MessageReceiverEnemyNotice::resetPayload() {
    _58 = 0x7fffffff;
    _5c = 0;
    mPos.set(sead::Vector3f::zero);

    mBaseProcLink_38[1].reset();
    mBaseProcLink_38[0].reset();
    _6c = false;
}

void* EnemyNormal::MessageSenderPos::getUserData() {
    return &pos;
}

}  // namespace uking::ai


#include "Game/Actor/AI/aiEnemyNormal.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actNoticedActorLinks.h"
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

// NON_MATCHING: Unimplemented, got tired
bool EnemyNormal::findNoticeableSound(TargetInfo* info, NoticeResponse* notice) {
    return true;
}
bool EnemyNormal::addNoticedSoundSourceLink() {
    TargetInfo info;
    NoticeResponse notice;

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

bool EnemyNormal::tryNoticePlayerAndChangeToPlayerFound(bool state) {
    auto actor = mActor;
    u16 flags = 0;
    auto source = findAwarenessSourceForNoticeKind(state, NoticeType::None, 0, &flags);
    if (!source) {
        return false;
    } else {
        TargetInfo info;
        auto link = &source->mBaseProcLink;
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
            int _a0 = source->_a0;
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
        // auto list = &aware->mAwareDataList;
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

// NON_MATCHING: Requires Enemy<Actor> or CombatActor<Actor>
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
            // if (auto enemy = sead::DyanmicCast<Enemy>(actor)) {
            //     setAttackerInfoWithArrowCorrection(enemy, info, info->mMtx);
            //  enemy._e64 = 1;
            //}
        }
        break;
    case NoticeType::Resign:
        break;
    }
}

void EnemyNormal::getNextStateOnChildEnd(ChangeMeStruct* notice) {
    if (isCurrentChild("プレイヤー発見") ||  // Player discovered
        isCurrentChild("不審者発見")) {      // Suspicious person discovered
        auto target = getEnemyTargetLink(mActor);
        NoticeType ntype = NoticeType::None;
        if (!target || !target->hasProc() || !isLinkedNpcFlagBit2000Set(target)) {
            auto child = getCurrentChild();
            if (child->isFinished()) {
                ntype = NoticeType::Player;
            }
        } else {
            ntype = NoticeType::Player;
        }
        notice->mNoticeType = ntype;
        notice->_4 |= 2;
    } else if (isCurrentChild("音気づき")) {  // Notice the sound
        notice->mNoticeType = NoticeType::None;
    } else if (isCurrentChild("行動中仲間発見")) {  // Found friends while on the move
        notice->mNoticeType = NoticeType::None;
    } else if (isCurrentChild("諦め")) {           // Resignation
        notice->mNoticeType = NoticeType::Resign;  // 0xffffffff
    } else {
        if (!isWaiting()) {
            notice->mNoticeType = NoticeType::Player;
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
    onNoticeTargetSet();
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
    case NoticeType::Resign:
        break;
    }
}

void EnemyNormal::getNextStateOnChildChangeable(ChangeMeStruct* notice) {
    if (isCurrentChild("プレイヤー発見") ||  // Player Discovered
        isCurrentChild("不審者発見")) {      // Suspicious person discovered
        if (isOutsideTerritory(getEnemyTargetPos(mActor), getEnemyTargetLinkOrEmpty(mActor), 1)) {
            auto link = getEnemyTargetLink(mActor);
            if (link && isPlayerProfile(link)) {
                notice->_4 |= 2;
            }
            notice->mNoticeType = NoticeType::Sound;
        }
    } else if (isCurrentChild("音気づき")) {  // Notice the Sound
        if (*mSoundLostTimer_s < 0) {
            return;
        }
        if (mSoundLostTimer_358 <= FLT_EPSILON) {
            notice->mNoticeType = NoticeType::None;
        }
    }
}
// NON_MATHCING:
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
    // Resignation || Noticing a Sound || Found Friends while on the move || Found a Sick Friend
    // || Sensing Threat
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

bool EnemyNormal::tryFillTargetInfoAnySource(TargetInfo* info, NoticeType type,
                                             NoticeResponse* notice) {
    if (!fillTargetInfoFromEnemyTarget(info, type, notice)) {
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
    mPos.set(sead::Vector3f::zero);

    mBaseProcLink_38[1].reset();
    mBaseProcLink_38[0].reset();
    _6c = false;
}

void* EnemyNormal::MessageSenderPos::getUserData() {
    return &pos;
}

}  // namespace uking::ai

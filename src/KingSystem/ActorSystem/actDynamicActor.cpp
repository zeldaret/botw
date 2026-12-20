#include "KingSystem/ActorSystem/actDynamicActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::act {

DynamicActor::DynamicActor(const CreateArg& arg) : Actor(arg) {}

bool DynamicActor::constructActorAtk(sead::Heap* heap) {
    if (actorHasTgtBody()) {
        mActorAtk = ActorAtk::makeForActor(this, heap);
        return mActorAtk != 0;
    }
    return true;
}
bool DynamicActor::initDropData(sead::Heap* heap) {
    mDropData = makeDropData(this, heap);
    return true;
}

void DynamicActor::onPreDeleteStart_(PrepareArg&) {}

void DynamicActor::deleteDropData() {
    if (mDropData) {
        mDropData->deleteDropData();
        mDropData = 0;
    }
}

int DynamicActor::getExtraHeapSize() {
    if (ksys::act::hasTag(this, 0x9dc91bb3)) {
        return 0xa90;
    }
    return 0;
}

// NON_MATCHING: mismatch on x2 register on sendMessage
void DynamicActor::postSensorCalc() {
    auto dmg = getDamageStatus();
    if (dmg) {                   // [0x9f] (159) at ->e78 offset in Enemy
        dmg->updateFromActor();  // 0x38 (7)
    }
    if (mMagne) {
        mMagne->updateMagneConnectEffectMtx();  // 0x40 (8)
    }
    auto mgr = getDamageMgr();               // [0x7f] 127
    if (mgr && mgr->getField54() == 0x22) {  // 0x40 (8)
        const ksys::MesTransceiverId* mTid = getMesTransceiverId();
        sendMessage(*mTid, 0x3000004, 0, 1);
    }
}

float DynamicActor::getFallHighestPosY() {  // vt148
    return mFallHeight_860;
}

void DynamicActor::clearElementState() {  // vt149
}

void DynamicActor::clearAllElementStates() {  // vt150
}

bool DynamicActor::hasElementState() {  // vt151
    return false;
}

bool DynamicActor::hasAnyElementState() {  // vt152
    return false;
}

float DynamicActor::getIceBreakDamageRatio() {  // vt153
    return 1.0;
}

int DynamicActor::isIceBreakableByAtk() {  // vt154
    return 0;
}

int DynamicActor::isElecCancelableByAtk() {  // vt155
    return 0;
}

void DynamicActor::initLife() {  // vt156
    auto maxLife = getMaxLife();
    auto life = getLife();
    if (life) {
        *life = maxLife;
    }
}

bool DynamicActor::createDamageMgr(sead::Heap* heap) {  // vt157
    if (hasAtkOrDamageParamMaybe(this)) {
        mDamageMgr = makeDamageMgr(this, heap);
        return mDamageMgr != 0;
    }
    return true;
}

void DynamicActor::destroyDamageMgr() {  // vt158
    auto mgr = mDamageMgr;
    if (mgr) {
        mgr->removeAllEntries();
        mgr->preDelete1();  // 0xc0
        mgr->preDelete2();  // 0xa8
        if (mDamageMgr) {
            delete mDamageMgr;  // 0x18 #3 (dtorDelete)
        }
        mDamageMgr = 0;
    }
}

CommonDamageStatus* DynamicActor::getDamageStatus() {  // vt159
    return 0;
}

// NON_MATCHING: Unimplemented
void DynamicActor::calcDamage() {}  // vt160

void DynamicActor::updateMtxFromController() {}  // vt161

int DynamicActor::isForceSmallRagdoll() {  // vt162
    return 0;
}

// Should be in the header
s32* DynamicActor::getLife() {
    return &mLife;
}

// Should be in the header
ksys::act::Actor** DynamicActor::getHeldState() {
    return &mHeldState;
}

// Should be in the header
ActorAtk* DynamicActor::getAtk() {
    return mActorAtk;
}

// Should be in the header
void* DynamicActor::getContactCollector() {
    return mContactCollector;
}

// Should be in the header
DamageMgr* DynamicActor::getDamageMgr() {
    return mDamageMgr;
}
// Should be in the header
MagneComponent* DynamicActor::getMagneComponent() {
    return mMagne;
}

// Should be in the header
void* DynamicActor::getDieInfo() {
    return &mDieInfo;
}

ksys::act::Actor* DynamicActor::getAttackerActor() {
    return 0;
}

DropData* DynamicActor::getDropData() {
    return mDropData;
}

void DynamicActor::getRagdollImpulseValuesMaybe2(int* par) {
    if (mRagdollHelper) {
        return mRagdollHelper->getRagdollImpulseValuesMaybe(par);
    }
    return;
}

void DynamicActor::startRagdollBlowFromDamage(int* par) {
    if (mRagdollHelper) {
        mRagdollHelper->startRagdollBlowFromDamage(par);
    }
}

float DynamicActor::getRagdollImpulseTimeSecMaybe() {
    if (mRagdollHelper) {
        return mRagdollHelper->getRagdollImpulseTimeSecMaybe();
    }
    return 0.0;
}

void DynamicActor::setRagdollMode(bool flag) {
    if (!mRagdollHelper) {
        return;
    }
    if (flag) {
        mRagdollHelper->startRagdoll();
    } else {
        mRagdollHelper->endRagdoll();
    }
}

bool DynamicActor::isDamageStatusUpdateSuspended() {
    auto status = getDamageStatus();
    if (status) {
        return status->isStatusUpdateSuspended();
    }
    return false;
}

void DynamicActor::onDeleteRequested_(DeleteReason reason) {
    ksys::act::Actor::onDeleteRequested_(reason);
    if (mMagne) {
        mMagne->cancelMagneGrabIfTarget();
    }
}

void DynamicActor::onSleepRequested_(SleepWakeReason reason) {
    ksys::act::Actor::onSleepRequested_(reason);
    if (mMagne) {
        mMagne->cancelMagneGrabIfTarget();
    }
}

void DynamicActor::deleteRagdollHelper() {
    if (mRagdollHelper) {
        mRagdollHelper->finalizeRagdollHelper();
        if (mRagdollHelper) {
            delete mRagdollHelper;
        }
        mRagdollHelper = nullptr;
    }
}

DynamicActor* DynamicActor::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) DynamicActor(arg);
}

void DynamicActor::destroyActorAtk() {
    if (mActorAtk) {
        mActorAtk->free();
        if (mActorAtk) {
            delete mActorAtk;
        }
        mActorAtk = nullptr;
    }
}

ksys::act::BaseProc::IsSpecialJobTypeResult
DynamicActor::isSpecialJobType_(ksys::act::JobType type) {
    if (getActorFlags2().isOn(ActorFlag2::_200) && PauseMgr::instance()->testFlag(2)) {
        return ksys::act::BaseProc::IsSpecialJobTypeResult::Yes;
    }

    return ksys::act::Actor::isSpecialJobType_(type);
}

#define NotDone ksys::act::BaseProc::PreDeletePrepareResult::NotDone
#define Done ksys::act::BaseProc::PreDeletePrepareResult::Done

// NON_MATCHING: Instructions reordered
bool DynamicActor::startPreparingForPreDelete_() {
    bool ok = ksys::act::Actor::prepareForPreDelete_() == NotDone;
    if (ok || (mRagdollHelper && !mRagdollHelper->removeRagdollFromWorldAndResetLinks())) {
        return false;
    }
    bool ret = true;
    if (mImpulseTerrorEmitter) {
        ret = mImpulseTerrorEmitter->removeSensorBody();
    }
    return ret;
}

// NON_MATCHING: Needs DynamicActorContactCollector and ActorContactCollector new()
bool DynamicActor::initContactCollector(sead::Heap* heap) {
    bool ok;
    auto controller = ksys::act::Actor::getCharacterController();
    if (!controller && (!mMainBody || !mMainBody->getContactPointInfo())) {
        ok = true;
    } else {
        auto cc = new (heap) DynamicActorContactCollector(this);
        mContactCollector = cc;
        ok = cc != nullptr;
    }
    return ok;
}

/*
  NON MATCHING: Unimplemented
void DynamicActor::onEnterCalcInit() {
    if(mMagne) {
        mMagne->init();
    }
}
*/

bool DynamicActor::initRagdollHelper(sead::Heap* heap) {
    bool ok;
    auto ragdoll = getRagdollInstance();
    if (!ragdoll) {
        ok = true;
    } else {
        auto ragdollHelper = new (heap) RagdollHelper(this);
        mRagdollHelper = ragdollHelper;
        ok = false;
        if (ragdollHelper) {
            ok = ragdollHelper->initRagdollHelper(heap);
            return ok;
        }
    }
    return ok;
}

/*
  NON_MATCHING: Unknown _a70 class
void DynamicActor::applyImpulse(int par2, int*par3, int par4, int par5, bool par6) {

}
*/

ksys::act::Actor* DynamicActor::getParentActor() {
    Actor* actor;
    if (getActorFlags2().isOff(ActorFlag2::_40000000)) {
        auto hasProc = mBaseProcLink_a80.hasProc();
        if (!hasProc) {
            return ksys::act::Actor::getParentActor();
        }
        actor = sead::DynamicCast<Actor>(mBaseProcLink_a80.getProc(nullptr, nullptr));
    } else {
        actor = sead::DynamicCast<Actor>(getConnectedCalcParent());
    }

    return actor;
}
}  // namespace uking::act

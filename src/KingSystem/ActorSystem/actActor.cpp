#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/AI/aiRootAi.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Framework/frmBaseProcLink.h"
#include "KingSystem/Framework/frmBaseProcMgr.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"

namespace ksys::act {

namespace {
frm::BaseProcLink sDummyBaseProcLink;
}  // namespace

frm::BaseProcLink& getDummyBaseProcLink() {
    return sDummyBaseProcLink;
}

Actor::Actor(const CreateArg& arg) : frm::BaseProc(arg) {
    mJobHandlers[frm::BaseProcMgr::getPreCalcJobType()] = &mPreCalcJob;
    mJobHandlers[frm::BaseProcMgr::getPostBgJobType()] = &mPostBgJob;
    mJobHandlers[frm::BaseProcMgr::getPostSensorJobType()] = &mPostSensorJob;
    mJobHandlers[frm::BaseProcMgr::getFrameEndJobType()] = &mFrameEndJob;

    mUnk1.actor = this;
    mUnk1._4 = 0;
}

Actor::~Actor() {
    // FIXME
}

void Actor::setMatrix(const sead::Matrix34f& mtx, const sead::Vector3f* scale) {
    mMtx = mtx;

    if (mFieldBodyGroup) {
        mHomeMtx = phys::System::instance()->getStaticCompoundMgr()->getInvTransformedMatrix(
            mFieldBodyGroup, mtx);
    } else {
        mHomeMtx = mtx;
    }

    if (scale)
        mScale = *scale;
}

void Actor::clearFlag(Actor::ActorFlag flag) {
    mActorFlags.resetBit(flag);
}

bool Actor::checkFlag(Actor::ActorFlag flag) const {
    return mActorFlags.isOnBit(flag);
}

void Actor::setFlag(Actor::ActorFlag flag) {
    setFlag(flag, true);
}

void Actor::setFlag(Actor::ActorFlag flag, bool on) {
    mActorFlags.changeBit(flag, on);
}

const sead::SafeString& Actor::getProfile() const {
    return mActorParam->getProfile();
}

const char* Actor::getUniqueName() const {
    const char* unique_name = nullptr;

    if (mMapObjIter.tryGetParamStringByKey(&unique_name, "UniqueName"))
        return unique_name;

    if (mUniqueName && mUniqueName->unique_name)
        unique_name = mUniqueName->unique_name->cstr();

    return unique_name;
}

void Actor::handleAck(const MessageAck& ack) {
    if (handleAck_())
        return;

    if (mRootAi)
        mRootAi->handleAck(ack);
}

int Actor::handleMessage(const Message& message) {
    const auto result = doHandleMessage_(message);
    switch (result) {
    default:
        return 0;
    case HandleMessageResult::_1:
        return 1;
    case HandleMessageResult::_2:
        forceJobPushes();
        return 1;
    }
}

phys::CharacterController* Actor::getCharacterController() {
    if (!mPhysics)
        return nullptr;
    return mPhysics->getCharacterController();
}

}  // namespace ksys::act

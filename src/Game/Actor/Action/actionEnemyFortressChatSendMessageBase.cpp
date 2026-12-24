#include "Game/Actor/Action/actionEnemyFortressChatSendMessageBase.h"

namespace uking::action {

EnemyFortressChatSendMessageBase::EnemyFortressChatSendMessageBase(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EnemyFortressChatSendMessageBase::~EnemyFortressChatSendMessageBase() = default;

bool EnemyFortressChatSendMessageBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EnemyFortressChatSendMessageBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void EnemyFortressChatSendMessageBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void EnemyFortressChatSendMessageBase::loadParams_() {
    getStaticParam(&mTryNum_s, "TryNum");
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

void EnemyFortressChatSendMessageBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

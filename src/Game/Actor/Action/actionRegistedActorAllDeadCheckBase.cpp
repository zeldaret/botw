#include "Game/Actor/Action/actionRegistedActorAllDeadCheckBase.h"

namespace uking::action {

RegistedActorAllDeadCheckBase::RegistedActorAllDeadCheckBase(const InitArg& arg)
    : RegistedActorUnitAction(arg) {}

RegistedActorAllDeadCheckBase::~RegistedActorAllDeadCheckBase() = default;

bool RegistedActorAllDeadCheckBase::init_(sead::Heap* heap) {
    return RegistedActorUnitAction::init_(heap);
}

void RegistedActorAllDeadCheckBase::enter_(ksys::act::ai::InlineParamPack* params) {
    RegistedActorUnitAction::enter_(params);
}

void RegistedActorAllDeadCheckBase::leave_() {
    RegistedActorUnitAction::leave_();
}

void RegistedActorAllDeadCheckBase::loadParams_() {
    RegistedActorUnitAction::loadParams_();
}

void RegistedActorAllDeadCheckBase::calc_() {
    RegistedActorUnitAction::calc_();
}

}  // namespace uking::action

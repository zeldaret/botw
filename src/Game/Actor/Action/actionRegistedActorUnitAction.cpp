#include "Game/Actor/Action/actionRegistedActorUnitAction.h"

namespace uking::action {

RegistedActorUnitAction::RegistedActorUnitAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

RegistedActorUnitAction::~RegistedActorUnitAction() = default;

bool RegistedActorUnitAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RegistedActorUnitAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void RegistedActorUnitAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void RegistedActorUnitAction::loadParams_() {
    getStaticParam(&mTeachSelfRegistedActor_s, "TeachSelfRegistedActor");
}

void RegistedActorUnitAction::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionRegistedActorBroadCastMessage.h"

namespace uking::action {

RegistedActorBroadCastMessage::RegistedActorBroadCastMessage(const InitArg& arg)
    : RegistedActorUnitAction(arg) {}

RegistedActorBroadCastMessage::~RegistedActorBroadCastMessage() = default;

bool RegistedActorBroadCastMessage::init_(sead::Heap* heap) {
    return RegistedActorUnitAction::init_(heap);
}

void RegistedActorBroadCastMessage::enter_(ksys::act::ai::InlineParamPack* params) {
    RegistedActorUnitAction::enter_(params);
}

void RegistedActorBroadCastMessage::leave_() {
    RegistedActorUnitAction::leave_();
}

void RegistedActorBroadCastMessage::loadParams_() {
    RegistedActorUnitAction::loadParams_();
}

void RegistedActorBroadCastMessage::calc_() {
    RegistedActorUnitAction::calc_();
}

}  // namespace uking::action

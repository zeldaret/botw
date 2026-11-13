#include "KingSystem/Game/Horse/Action/actionHorseSwimToTargetActionBase.h"

namespace ksys::game {

HorseSwimToTargetActionBase::HorseSwimToTargetActionBase(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

HorseSwimToTargetActionBase::~HorseSwimToTargetActionBase() = default;

bool HorseSwimToTargetActionBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseSwimToTargetActionBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void HorseSwimToTargetActionBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void HorseSwimToTargetActionBase::loadParams_() {}

void HorseSwimToTargetActionBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace ksys::game

#include "Game/Actor/Action/actionHorseSwimToTargetActor.h"

namespace uking::action {

HorseSwimToTargetActor::HorseSwimToTargetActor(const InitArg& arg)
    : HorseSwimToTargetActionBase(arg) {}

HorseSwimToTargetActor::~HorseSwimToTargetActor() = default;

bool HorseSwimToTargetActor::init_(sead::Heap* heap) {
    return HorseSwimToTargetActionBase::init_(heap);
}

void HorseSwimToTargetActor::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseSwimToTargetActionBase::enter_(params);
}

void HorseSwimToTargetActor::leave_() {
    HorseSwimToTargetActionBase::leave_();
}

void HorseSwimToTargetActor::loadParams_() {
    HorseSwimToTargetActionBase::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void HorseSwimToTargetActor::calc_() {
    HorseSwimToTargetActionBase::calc_();
}

}  // namespace uking::action

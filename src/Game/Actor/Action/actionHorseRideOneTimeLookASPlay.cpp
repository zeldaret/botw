#include "Game/Actor/Action/actionHorseRideOneTimeLookASPlay.h"

namespace uking::action {

HorseRideOneTimeLookASPlay::HorseRideOneTimeLookASPlay(const InitArg& arg)
    : HorseRideLookWait(arg) {}

HorseRideOneTimeLookASPlay::~HorseRideOneTimeLookASPlay() = default;

bool HorseRideOneTimeLookASPlay::init_(sead::Heap* heap) {
    return HorseRideLookWait::init_(heap);
}

void HorseRideOneTimeLookASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideLookWait::enter_(params);
}

void HorseRideOneTimeLookASPlay::leave_() {
    HorseRideLookWait::leave_();
}

void HorseRideOneTimeLookASPlay::loadParams_() {
    HorseRideLookWait::loadParams_();
}

void HorseRideOneTimeLookASPlay::calc_() {
    HorseRideLookWait::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionAirOctaFloat.h"

namespace uking::action {

AirOctaFloat::AirOctaFloat(const InitArg& arg) : AirOctaMove(arg) {}

AirOctaFloat::~AirOctaFloat() = default;

bool AirOctaFloat::init_(sead::Heap* heap) {
    return AirOctaMove::init_(heap);
}

void AirOctaFloat::enter_(ksys::act::ai::InlineParamPack* params) {
    AirOctaMove::enter_(params);
}

void AirOctaFloat::leave_() {
    AirOctaMove::leave_();
}

void AirOctaFloat::loadParams_() {
    AirOctaMove::loadParams_();
}

void AirOctaFloat::calc_() {
    AirOctaMove::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionAirOctaMove.h"

namespace uking::action {

AirOctaMove::AirOctaMove(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AirOctaMove::~AirOctaMove() = default;

bool AirOctaMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AirOctaMove::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void AirOctaMove::leave_() {
    ksys::act::ai::Action::leave_();
}

void AirOctaMove::loadParams_() {
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mGoalInSuccessEnd_s, "GoalInSuccessEnd");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

void AirOctaMove::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

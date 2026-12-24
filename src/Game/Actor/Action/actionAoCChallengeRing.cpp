#include "Game/Actor/Action/actionAoCChallengeRing.h"

namespace uking::action {

AoCChallengeRing::AoCChallengeRing(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AoCChallengeRing::~AoCChallengeRing() = default;

bool AoCChallengeRing::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AoCChallengeRing::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void AoCChallengeRing::leave_() {
    ksys::act::ai::Action::leave_();
}

void AoCChallengeRing::loadParams_() {
    getMapUnitParam(&mGimmickTimeLimit_m, "GimmickTimeLimit");
    getMapUnitParam(&mIsBillboard_m, "IsBillboard");
}

void AoCChallengeRing::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

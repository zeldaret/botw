#include "Game/Actor/Action/actionChallengeChainRing.h"

namespace uking::action {

ChallengeChainRing::ChallengeChainRing(const InitArg& arg) : AoCChallengeRing(arg) {}

ChallengeChainRing::~ChallengeChainRing() = default;

bool ChallengeChainRing::init_(sead::Heap* heap) {
    return AoCChallengeRing::init_(heap);
}

void ChallengeChainRing::enter_(ksys::act::ai::InlineParamPack* params) {
    AoCChallengeRing::enter_(params);
}

void ChallengeChainRing::leave_() {
    AoCChallengeRing::leave_();
}

void ChallengeChainRing::loadParams_() {
    AoCChallengeRing::loadParams_();
    getMapUnitParam(&mChainRingOrbitSpeed_m, "ChainRingOrbitSpeed");
    getMapUnitParam(&mIsFirstNode_m, "IsFirstNode");
}

void ChallengeChainRing::calc_() {
    AoCChallengeRing::calc_();
}

}  // namespace uking::action

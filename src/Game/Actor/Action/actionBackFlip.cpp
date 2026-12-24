#include "Game/Actor/Action/actionBackFlip.h"

namespace uking::action {

BackFlip::BackFlip(const InitArg& arg) : ASPlayRotateToTarget(arg) {}

BackFlip::~BackFlip() = default;

bool BackFlip::init_(sead::Heap* heap) {
    return ASPlayRotateToTarget::init_(heap);
}

void BackFlip::enter_(ksys::act::ai::InlineParamPack* params) {
    ASPlayRotateToTarget::enter_(params);
}

void BackFlip::leave_() {
    ASPlayRotateToTarget::leave_();
}

void BackFlip::loadParams_() {
    ASPlayRotateToTarget::loadParams_();
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mPosRestRatio_s, "PosRestRatio");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mNearGrHeight_s, "NearGrHeight");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

void BackFlip::calc_() {
    ASPlayRotateToTarget::calc_();
}

}  // namespace uking::action

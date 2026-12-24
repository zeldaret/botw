#include "Game/Actor/Action/actionGolemThrowPartsToTarget.h"

namespace uking::action {

GolemThrowPartsToTarget::GolemThrowPartsToTarget(const InitArg& arg) : GolemThrowParts(arg) {}

GolemThrowPartsToTarget::~GolemThrowPartsToTarget() = default;

bool GolemThrowPartsToTarget::init_(sead::Heap* heap) {
    return GolemThrowParts::init_(heap);
}

void GolemThrowPartsToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    GolemThrowParts::enter_(params);
}

void GolemThrowPartsToTarget::leave_() {
    GolemThrowParts::leave_();
}

void GolemThrowPartsToTarget::loadParams_() {
    GolemThrowParts::loadParams_();
    getStaticParam(&mShootPitchMin_s, "ShootPitchMin");
    getStaticParam(&mShootPitchMax_s, "ShootPitchMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GolemThrowPartsToTarget::calc_() {
    GolemThrowParts::calc_();
}

}  // namespace uking::action

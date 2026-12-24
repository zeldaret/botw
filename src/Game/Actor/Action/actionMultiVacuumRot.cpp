#include "Game/Actor/Action/actionMultiVacuumRot.h"

namespace uking::action {

MultiVacuumRot::MultiVacuumRot(const InitArg& arg) : MultiVacuum(arg) {}

MultiVacuumRot::~MultiVacuumRot() = default;

bool MultiVacuumRot::init_(sead::Heap* heap) {
    return MultiVacuum::init_(heap);
}

void MultiVacuumRot::enter_(ksys::act::ai::InlineParamPack* params) {
    MultiVacuum::enter_(params);
}

void MultiVacuumRot::leave_() {
    MultiVacuum::leave_();
}

void MultiVacuumRot::loadParams_() {
    MultiVacuum::loadParams_();
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void MultiVacuumRot::calc_() {
    MultiVacuum::calc_();
}

}  // namespace uking::action

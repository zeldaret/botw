#include "Game/Actor/Action/actionMultiVacuumRotScaleTimeByDist.h"

namespace uking::action {

MultiVacuumRotScaleTimeByDist::MultiVacuumRotScaleTimeByDist(const InitArg& arg)
    : MultiVacuumRot(arg) {}

MultiVacuumRotScaleTimeByDist::~MultiVacuumRotScaleTimeByDist() = default;

bool MultiVacuumRotScaleTimeByDist::init_(sead::Heap* heap) {
    return MultiVacuumRot::init_(heap);
}

void MultiVacuumRotScaleTimeByDist::enter_(ksys::act::ai::InlineParamPack* params) {
    MultiVacuumRot::enter_(params);
}

void MultiVacuumRotScaleTimeByDist::leave_() {
    MultiVacuumRot::leave_();
}

void MultiVacuumRotScaleTimeByDist::loadParams_() {
    MultiVacuumRot::loadParams_();
    getStaticParam(&mMaxTimeDist_s, "MaxTimeDist");
}

void MultiVacuumRotScaleTimeByDist::calc_() {
    MultiVacuumRot::calc_();
}

}  // namespace uking::action

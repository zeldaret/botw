#include "Game/Actor/Action/actionWarpPlayerToDestination.h"

namespace uking::action {

WarpPlayerToDestination::WarpPlayerToDestination(const InitArg& arg) : DemoWarpPlayerBase(arg) {}

WarpPlayerToDestination::~WarpPlayerToDestination() = default;

bool WarpPlayerToDestination::init_(sead::Heap* heap) {
    return DemoWarpPlayerBase::init_(heap);
}

void WarpPlayerToDestination::enter_(ksys::act::ai::InlineParamPack* params) {
    DemoWarpPlayerBase::enter_(params);
}

void WarpPlayerToDestination::leave_() {
    DemoWarpPlayerBase::leave_();
}

void WarpPlayerToDestination::loadParams_() {
    DemoWarpPlayerBase::loadParams_();
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
}

void WarpPlayerToDestination::calc_() {
    DemoWarpPlayerBase::calc_();
}

}  // namespace uking::action

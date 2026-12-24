#include "Game/Actor/Action/actionWarpPlayerToAnchor.h"

namespace uking::action {

WarpPlayerToAnchor::WarpPlayerToAnchor(const InitArg& arg) : DemoWarpPlayerBase(arg) {}

WarpPlayerToAnchor::~WarpPlayerToAnchor() = default;

bool WarpPlayerToAnchor::init_(sead::Heap* heap) {
    return DemoWarpPlayerBase::init_(heap);
}

void WarpPlayerToAnchor::enter_(ksys::act::ai::InlineParamPack* params) {
    DemoWarpPlayerBase::enter_(params);
}

void WarpPlayerToAnchor::leave_() {
    DemoWarpPlayerBase::leave_();
}

void WarpPlayerToAnchor::loadParams_() {
    DemoWarpPlayerBase::loadParams_();
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mAnchorName_d, "AnchorName");
}

void WarpPlayerToAnchor::calc_() {
    DemoWarpPlayerBase::calc_();
}

}  // namespace uking::action

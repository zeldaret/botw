#include "Game/Actor/Action/actionDemoWarpPlayerBase.h"

namespace uking::action {

DemoWarpPlayerBase::DemoWarpPlayerBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoWarpPlayerBase::~DemoWarpPlayerBase() = default;

bool DemoWarpPlayerBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DemoWarpPlayerBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void DemoWarpPlayerBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void DemoWarpPlayerBase::loadParams_() {}

void DemoWarpPlayerBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

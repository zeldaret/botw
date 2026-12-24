#include "Game/Actor/Action/actionDisappear.h"

namespace uking::action {

Disappear::Disappear(const InitArg& arg) : OnetimeStopBase(arg) {}

Disappear::~Disappear() = default;

bool Disappear::init_(sead::Heap* heap) {
    return OnetimeStopBase::init_(heap);
}

void Disappear::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopBase::enter_(params);
}

void Disappear::leave_() {
    OnetimeStopBase::leave_();
}

void Disappear::loadParams_() {
    StopBase::loadParams_();
}

void Disappear::calc_() {
    OnetimeStopBase::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionIgniteCarriedActor.h"

namespace uking::action {

IgniteCarriedActor::IgniteCarriedActor(const InitArg& arg) : OnetimeStopASPlay(arg) {}

IgniteCarriedActor::~IgniteCarriedActor() = default;

bool IgniteCarriedActor::init_(sead::Heap* heap) {
    return OnetimeStopASPlay::init_(heap);
}

void IgniteCarriedActor::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
}

void IgniteCarriedActor::leave_() {
    OnetimeStopASPlay::leave_();
}

void IgniteCarriedActor::loadParams_() {
    OnetimeStopASPlay::loadParams_();
}

void IgniteCarriedActor::calc_() {
    OnetimeStopASPlay::calc_();
}

}  // namespace uking::action

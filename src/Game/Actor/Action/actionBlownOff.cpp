#include "Game/Actor/Action/actionBlownOff.h"

namespace uking::action {

BlownOff::BlownOff(const InitArg& arg) : RagdollWithAS(arg) {}

BlownOff::~BlownOff() = default;

bool BlownOff::init_(sead::Heap* heap) {
    return RagdollWithAS::init_(heap);
}

void BlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    RagdollWithAS::enter_(params);
}

void BlownOff::leave_() {
    RagdollWithAS::leave_();
}

void BlownOff::loadParams_() {
    getStaticParam(&mAddTime_s, "AddTime");
    getStaticParam(&mLifeReflexRatio_s, "LifeReflexRatio");
    getStaticParam(&mImpulseRatio_s, "ImpulseRatio");
    RagdollWithAS::loadParams_();
}

void BlownOff::calc_() {
    RagdollWithAS::calc_();
}

}  // namespace uking::action

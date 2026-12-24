#include "Game/Actor/Action/actionThrownDown.h"

namespace uking::action {

ThrownDown::ThrownDown(const InitArg& arg) : RagdollWithAS(arg) {}

ThrownDown::~ThrownDown() = default;

bool ThrownDown::init_(sead::Heap* heap) {
    return RagdollWithAS::init_(heap);
}

void ThrownDown::enter_(ksys::act::ai::InlineParamPack* params) {
    RagdollWithAS::enter_(params);
}

void ThrownDown::leave_() {
    RagdollWithAS::leave_();
}

void ThrownDown::loadParams_() {
    RagdollWithAS::loadParams_();
    getDynamicParam(&mSetupSpeed_d, "SetupSpeed");
}

void ThrownDown::calc_() {
    RagdollWithAS::calc_();
}

}  // namespace uking::action

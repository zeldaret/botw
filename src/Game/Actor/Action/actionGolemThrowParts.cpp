#include "Game/Actor/Action/actionGolemThrowParts.h"

namespace uking::action {

GolemThrowParts::GolemThrowParts(const InitArg& arg) : OnetimeStopBase(arg) {}

GolemThrowParts::~GolemThrowParts() = default;

bool GolemThrowParts::init_(sead::Heap* heap) {
    return OnetimeStopBase::init_(heap);
}

void GolemThrowParts::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopBase::enter_(params);
}

void GolemThrowParts::leave_() {
    OnetimeStopBase::leave_();
}

void GolemThrowParts::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mTgtBodyName_s, "TgtBodyName");
    getStaticParam(&mChmObjectName_s, "ChmObjectName");
    // FIXME: CALL sub_71005E1BE8 @ 0x71005e1be8
    // FIXME: CALL sub_71005E1BE8 @ 0x71005e1be8
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

void GolemThrowParts::calc_() {
    OnetimeStopBase::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionAvoidCloseMoveAcc.h"

namespace uking::action {

AvoidCloseMoveAcc::AvoidCloseMoveAcc(const InitArg& arg) : AvoidCloseMoveBase(arg) {}

AvoidCloseMoveAcc::~AvoidCloseMoveAcc() = default;

bool AvoidCloseMoveAcc::init_(sead::Heap* heap) {
    return AvoidCloseMoveBase::init_(heap);
}

void AvoidCloseMoveAcc::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidCloseMoveBase::enter_(params);
}

void AvoidCloseMoveAcc::leave_() {
    AvoidCloseMoveBase::leave_();
}

void AvoidCloseMoveAcc::loadParams_() {
    AvoidCloseMoveBase::loadParams_();
    getStaticParam(&mAccRatio_s, "AccRatio");
}

void AvoidCloseMoveAcc::calc_() {
    AvoidCloseMoveBase::calc_();
}

}  // namespace uking::action

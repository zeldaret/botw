#include "Game/Actor/Action/actionDestPosMoveBase.h"

namespace uking::action {

DestPosMoveBase::DestPosMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DestPosMoveBase::~DestPosMoveBase() = default;

bool DestPosMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DestPosMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void DestPosMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void DestPosMoveBase::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mASName_d, "ASName");
}

void DestPosMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

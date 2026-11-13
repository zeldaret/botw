#include "Game/Actor/Action/actionSubAnmKnockBackShock.h"

namespace uking::action {

SubAnmKnockBackShock::SubAnmKnockBackShock(const InitArg& arg) : KnockBackShock(arg) {}

SubAnmKnockBackShock::~SubAnmKnockBackShock() = default;

bool SubAnmKnockBackShock::init_(sead::Heap* heap) {
    return KnockBackShock::init_(heap);
}

void SubAnmKnockBackShock::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackShock::enter_(params);
}

void SubAnmKnockBackShock::leave_() {
    KnockBackShock::leave_();
}

void SubAnmKnockBackShock::loadParams_() {
    KnockBackShock::loadParams_();
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
}

void SubAnmKnockBackShock::calc_() {
    KnockBackShock::calc_();
}

}  // namespace uking::action

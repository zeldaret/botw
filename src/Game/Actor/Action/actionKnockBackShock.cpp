#include "Game/Actor/Action/actionKnockBackShock.h"

namespace uking::action {

KnockBackShock::KnockBackShock(const InitArg& arg) : SimpleKnockBackShock(arg) {}

KnockBackShock::~KnockBackShock() = default;

bool KnockBackShock::init_(sead::Heap* heap) {
    return SimpleKnockBackShock::init_(heap);
}

void KnockBackShock::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleKnockBackShock::enter_(params);
}

void KnockBackShock::leave_() {
    SimpleKnockBackShock::leave_();
}

void KnockBackShock::loadParams_() {
    SimpleKnockBackShock::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void KnockBackShock::calc_() {
    SimpleKnockBackShock::calc_();
}

}  // namespace uking::action

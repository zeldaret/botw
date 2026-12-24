#include "Game/Actor/Action/actionKnockBackBackwardBase.h"

namespace uking::action {

KnockBackBackwardBase::KnockBackBackwardBase(const InitArg& arg) : KnockBackBase(arg) {}

KnockBackBackwardBase::~KnockBackBackwardBase() = default;

bool KnockBackBackwardBase::init_(sead::Heap* heap) {
    return KnockBackBase::init_(heap);
}

void KnockBackBackwardBase::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackBase::enter_(params);
}

void KnockBackBackwardBase::leave_() {
    KnockBackBase::leave_();
}

void KnockBackBackwardBase::loadParams_() {
    KnockBackBase::loadParams_();
}

void KnockBackBackwardBase::calc_() {
    KnockBackBase::calc_();
}

}  // namespace uking::action

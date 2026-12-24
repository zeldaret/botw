#include "Game/Actor/Action/actionGuard.h"

namespace uking::action {

Guard::Guard(const InitArg& arg) : KnockBackBase(arg) {}

void Guard::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackBase::enter_(params);
}

void Guard::loadParams_() {
    KnockBackBase::loadParams_();
    getStaticParam(&mRotSubsAngRate_s, "RotSubsAngRate");
}

void Guard::calc_() {
    KnockBackBase::calc_();
}

}  // namespace uking::action

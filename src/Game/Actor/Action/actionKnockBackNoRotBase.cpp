#include "Game/Actor/Action/actionKnockBackNoRotBase.h"

namespace uking::action {

KnockBackNoRotBase::KnockBackNoRotBase(const InitArg& arg) : KnockBackBase(arg) {}

void KnockBackNoRotBase::enter_(ksys::act::ai::InlineParamPack* params) {
    KnockBackBase::enter_(params);
}

void KnockBackNoRotBase::calc_() {
    KnockBackBase::calc_();
}

}  // namespace uking::action

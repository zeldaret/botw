#include "KingSystem/ActorSystem/Action/actionSimpleAnmDrivenActionBase.h"

namespace ksys::act::ai {

SimpleAnmDrivenActionBase::SimpleAnmDrivenActionBase(const InitArg& arg) : Action(arg) {}

SimpleAnmDrivenActionBase::~SimpleAnmDrivenActionBase() = default;

bool SimpleAnmDrivenActionBase::init_(sead::Heap* heap) {
    return Action::init_(heap);
}

void SimpleAnmDrivenActionBase::enter_(InlineParamPack* params) {
    Action::enter_(params);
}

void SimpleAnmDrivenActionBase::leave_() {
    Action::leave_();
}

void SimpleAnmDrivenActionBase::loadParams_() {}

void SimpleAnmDrivenActionBase::calc_() {
    Action::calc_();
}

}  // namespace ksys::act::ai

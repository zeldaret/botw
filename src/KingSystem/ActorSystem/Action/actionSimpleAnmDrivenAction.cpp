#include "KingSystem/ActorSystem/Action/actionSimpleAnmDrivenAction.h"

namespace ksys::act::ai {

SimpleAnmDrivenAction::SimpleAnmDrivenAction(const InitArg& arg) : SimpleAnmDrivenActionBase(arg) {}

SimpleAnmDrivenAction::~SimpleAnmDrivenAction() = default;

bool SimpleAnmDrivenAction::init_(sead::Heap* heap) {
    return SimpleAnmDrivenActionBase::init_(heap);
}

void SimpleAnmDrivenAction::enter_(InlineParamPack* params) {
    SimpleAnmDrivenActionBase::enter_(params);
}

void SimpleAnmDrivenAction::leave_() {
    SimpleAnmDrivenActionBase::leave_();
}

void SimpleAnmDrivenAction::loadParams_() {
    SimpleAnmDrivenActionBase::loadParams_();
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mDemoASName_d, "DemoASName");
}

void SimpleAnmDrivenAction::calc_() {
    SimpleAnmDrivenActionBase::calc_();
}

}  // namespace ksys::act::ai

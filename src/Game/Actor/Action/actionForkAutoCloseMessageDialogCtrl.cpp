#include "Game/Actor/Action/actionForkAutoCloseMessageDialogCtrl.h"

namespace uking::action {

ForkAutoCloseMessageDialogCtrl::ForkAutoCloseMessageDialogCtrl(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkAutoCloseMessageDialogCtrl::~ForkAutoCloseMessageDialogCtrl() = default;

bool ForkAutoCloseMessageDialogCtrl::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAutoCloseMessageDialogCtrl::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ForkAutoCloseMessageDialogCtrl::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkAutoCloseMessageDialogCtrl::loadParams_() {
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
}

void ForkAutoCloseMessageDialogCtrl::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionForkBeastGanonMessageDialogCtrl.h"

namespace uking::action {

ForkBeastGanonMessageDialogCtrl::ForkBeastGanonMessageDialogCtrl(const InitArg& arg)
    : ForkAutoCloseMessageDialogCtrl(arg) {}

ForkBeastGanonMessageDialogCtrl::~ForkBeastGanonMessageDialogCtrl() = default;

bool ForkBeastGanonMessageDialogCtrl::init_(sead::Heap* heap) {
    return ForkAutoCloseMessageDialogCtrl::init_(heap);
}

void ForkBeastGanonMessageDialogCtrl::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAutoCloseMessageDialogCtrl::enter_(params);
}

void ForkBeastGanonMessageDialogCtrl::leave_() {
    ForkAutoCloseMessageDialogCtrl::leave_();
}

void ForkBeastGanonMessageDialogCtrl::loadParams_() {
    ForkAutoCloseMessageDialogCtrl::loadParams_();
    getAITreeVariable(&mGanonBeastVoiceSequenceCount_a, "GanonBeastVoiceSequenceCount");
    getAITreeVariable(&mInBeastGanonVoiceSequence_a, "InBeastGanonVoiceSequence");
}

void ForkBeastGanonMessageDialogCtrl::calc_() {
    ForkAutoCloseMessageDialogCtrl::calc_();
}

}  // namespace uking::action

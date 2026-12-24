#include "Game/Actor/Action/actionEventNullASPlay.h"

namespace uking::action {

EventNullASPlay::EventNullASPlay(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventNullASPlay::~EventNullASPlay() = default;

bool EventNullASPlay::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventNullASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_d.cstr(), *mIsIgnoreSame_d, *mASSlot_d, *mSequenceBank_d, -1.0);
    mFlags.set(ksys::act::ai::Action::Flag::Changeable);
}

void EventNullASPlay::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventNullASPlay::loadParams_() {
    getDynamicParam(&mASSlot_d, "ASSlot");
    getDynamicParam(&mSequenceBank_d, "SequenceBank");
    getDynamicParam(&mIsIgnoreSame_d, "IsIgnoreSame");
    getDynamicParam(&mIsChangeable_d, "IsChangeable");
    getDynamicParam(&mASName_d, "ASName");
}

void EventNullASPlay::calc_() {
    if (!isFailed() && isFinishedAS(*mASSlot_d, *mSequenceBank_d)) {
        setFinished();
    }
}

}  // namespace uking::action

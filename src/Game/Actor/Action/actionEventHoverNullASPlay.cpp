#include "Game/Actor/Action/actionEventHoverNullASPlay.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

EventHoverNullASPlay::EventHoverNullASPlay(const InitArg& arg) : EventNullASPlay(arg) {}

EventHoverNullASPlay::~EventHoverNullASPlay() = default;

bool EventHoverNullASPlay::init_(sead::Heap* heap) {
    return EventNullASPlay::init_(heap);
}

void EventHoverNullASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    EventNullASPlay::enter_(params);

    mCharacterStateChanger.changeCharacterState(mActor->getCharacterController(),
                                                ksys::phys::CharacterController::State::FreeMoving);
}

void EventHoverNullASPlay::leave_() {
    resetAllMotion(mActor);

    EventNullASPlay::leave_();
}

void EventHoverNullASPlay::loadParams_() {
    EventNullASPlay::loadParams_();
}

void EventHoverNullASPlay::calc_() {
    EventNullASPlay::calc_();
}

}  // namespace uking::action

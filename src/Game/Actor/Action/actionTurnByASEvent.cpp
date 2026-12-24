#include "Game/Actor/Action/actionTurnByASEvent.h"

namespace uking::action {

TurnByASEvent::TurnByASEvent(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TurnByASEvent::~TurnByASEvent() = default;

bool TurnByASEvent::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TurnByASEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void TurnByASEvent::leave_() {
    ksys::act::ai::Action::leave_();
}

void TurnByASEvent::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mRotBaseBoneName_s, "RotBaseBoneName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void TurnByASEvent::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

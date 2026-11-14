#include "Game/Actor/Action/actionDemoTurnToActor.h"

namespace uking::action {

DemoTurnToActor::DemoTurnToActor(const InitArg& arg) : SimpleAnmDrivenAction(arg) {}

DemoTurnToActor::~DemoTurnToActor() = default;

bool DemoTurnToActor::init_(sead::Heap* heap) {
    return SimpleAnmDrivenAction::init_(heap);
}

void DemoTurnToActor::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleAnmDrivenAction::enter_(params);
}

void DemoTurnToActor::leave_() {
    SimpleAnmDrivenAction::leave_();
}

void DemoTurnToActor::loadParams_() {
    SimpleAnmDrivenAction::loadParams_();
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

void DemoTurnToActor::calc_() {
    SimpleAnmDrivenAction::calc_();
}

}  // namespace uking::action

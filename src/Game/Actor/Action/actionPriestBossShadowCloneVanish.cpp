#include "Game/Actor/Action/actionPriestBossShadowCloneVanish.h"

namespace uking::action {

PriestBossShadowCloneVanish::PriestBossShadowCloneVanish(const InitArg& arg) : PriestBoss(arg) {}

PriestBossShadowCloneVanish::~PriestBossShadowCloneVanish() = default;

bool PriestBossShadowCloneVanish::init_(sead::Heap* heap) {
    return PriestBoss::init_(heap);
}

void PriestBossShadowCloneVanish::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBoss::enter_(params);
}

void PriestBossShadowCloneVanish::leave_() {
    PriestBoss::leave_();
}

void PriestBossShadowCloneVanish::loadParams_() {
    PriestBoss::loadParams_();
    getStaticParam(&mDelayFrames_s, "DelayFrames");
}

void PriestBossShadowCloneVanish::calc_() {
    PriestBoss::calc_();
}

}  // namespace uking::action

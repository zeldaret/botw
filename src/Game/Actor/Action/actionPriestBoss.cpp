#include "Game/Actor/Action/actionPriestBoss.h"

namespace uking::action {

PriestBoss::PriestBoss(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PriestBoss::~PriestBoss() = default;

bool PriestBoss::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PriestBoss::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void PriestBoss::leave_() {
    ksys::act::ai::Action::leave_();
}

void PriestBoss::loadParams_() {
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

void PriestBoss::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

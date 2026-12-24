#include "Game/Actor/Action/actionAttackWithAS.h"

namespace uking::action {

AttackWithAS::AttackWithAS(const InitArg& arg) : TurnByASEvent(arg) {}

AttackWithAS::~AttackWithAS() = default;

bool AttackWithAS::init_(sead::Heap* heap) {
    return TurnByASEvent::init_(heap);
}

void AttackWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnByASEvent::enter_(params);
}

void AttackWithAS::leave_() {
    TurnByASEvent::leave_();
}

void AttackWithAS::loadParams_() {
    TurnByASEvent::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void AttackWithAS::calc_() {
    TurnByASEvent::calc_();
}

}  // namespace uking::action

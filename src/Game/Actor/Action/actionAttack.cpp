#include "Game/Actor/Action/actionAttack.h"

namespace uking::action {

Attack::Attack(const InitArg& arg) : StopWeaponAttackBase(arg) {}

Attack::~Attack() = default;

void Attack::enter_(ksys::act::ai::InlineParamPack* params) {
    StopWeaponAttackBase::enter_(params);
}

void Attack::leave_() {
    StopWeaponAttackBase::leave_();
}

void Attack::loadParams_() {
    StopWeaponAttackBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void Attack::calc_() {
    StopWeaponAttackBase::calc_();
}

}  // namespace uking::action

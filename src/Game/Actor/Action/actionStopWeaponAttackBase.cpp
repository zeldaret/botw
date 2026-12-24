#include "Game/Actor/Action/actionStopWeaponAttackBase.h"

namespace uking::action {

StopWeaponAttackBase::StopWeaponAttackBase(const InitArg& arg) : StopBase(arg) {}

StopWeaponAttackBase::~StopWeaponAttackBase() = default;

bool StopWeaponAttackBase::init_(sead::Heap* heap) {
    return StopBase::init_(heap);
}

void StopWeaponAttackBase::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
}

void StopWeaponAttackBase::leave_() {
    StopBase::leave_();
}

void StopWeaponAttackBase::loadParams_() {
    StopBase::loadParams_();
}

void StopWeaponAttackBase::calc_() {
    StopBase::calc_();
}

}  // namespace uking::action

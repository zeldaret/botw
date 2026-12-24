#include "Game/Actor/Action/actionEquipWeaponUse.h"

namespace uking::action {

EquipWeaponUse::EquipWeaponUse(const InitArg& arg) : TimeredASPlay(arg) {}

EquipWeaponUse::~EquipWeaponUse() = default;

bool EquipWeaponUse::init_(sead::Heap* heap) {
    return TimeredASPlay::init_(heap);
}

void EquipWeaponUse::enter_(ksys::act::ai::InlineParamPack* params) {
    TimeredASPlay::enter_(params);
}

void EquipWeaponUse::leave_() {
    TimeredASPlay::leave_();
}

void EquipWeaponUse::loadParams_() {
    TimeredASPlay::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSignalOnTime_s, "SignalOnTime");
}

void EquipWeaponUse::calc_() {
    TimeredASPlay::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionHornUse.h"

namespace uking::action {

HornUse::HornUse(const InitArg& arg) : EquipWeaponUse(arg) {}

HornUse::~HornUse() = default;

bool HornUse::init_(sead::Heap* heap) {
    return EquipWeaponUse::init_(heap);
}

void HornUse::enter_(ksys::act::ai::InlineParamPack* params) {
    EquipWeaponUse::enter_(params);
}

void HornUse::leave_() {
    EquipWeaponUse::leave_();
}

void HornUse::loadParams_() {
    EquipWeaponUse::loadParams_();
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mSpreadTime_s, "SpreadTime");
    getStaticParam(&mTerrorLevel_s, "TerrorLevel");
    getStaticParam(&mNoticeMaskState_s, "NoticeMaskState");
}

void HornUse::calc_() {
    EquipWeaponUse::calc_();
}

}  // namespace uking::action

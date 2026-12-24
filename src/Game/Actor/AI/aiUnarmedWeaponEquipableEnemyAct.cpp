#include "Game/Actor/AI/aiUnarmedWeaponEquipableEnemyAct.h"

namespace uking::ai {

UnarmedWeaponEquipableEnemyAct::UnarmedWeaponEquipableEnemyAct(const InitArg& arg)
    : EnemySearchEquipItem(arg) {}

UnarmedWeaponEquipableEnemyAct::~UnarmedWeaponEquipableEnemyAct() = default;

bool UnarmedWeaponEquipableEnemyAct::init_(sead::Heap* heap) {
    return EnemySearchEquipItem::init_(heap);
}

void UnarmedWeaponEquipableEnemyAct::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemySearchEquipItem::enter_(params);
}

void UnarmedWeaponEquipableEnemyAct::leave_() {
    EnemySearchEquipItem::leave_();
}

void UnarmedWeaponEquipableEnemyAct::loadParams_() {
    EnemySearchEquipItem::loadParams_();
}

}  // namespace uking::ai

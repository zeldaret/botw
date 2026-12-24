#include "Game/Actor/AI/aiEquipShieldEnemySearchWeapon.h"

namespace uking::ai {

EquipShieldEnemySearchWeapon::EquipShieldEnemySearchWeapon(const InitArg& arg)
    : EnemySearchEquipItem(arg) {}

EquipShieldEnemySearchWeapon::~EquipShieldEnemySearchWeapon() = default;

void EquipShieldEnemySearchWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemySearchEquipItem::enter_(params);
}

void EquipShieldEnemySearchWeapon::leave_() {
    EnemySearchEquipItem::leave_();
}

void EquipShieldEnemySearchWeapon::loadParams_() {
    EnemySearchEquipItem::loadParams_();
}

}  // namespace uking::ai

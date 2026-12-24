#include "Game/Actor/AI/aiEnemySearchEquipItem.h"

namespace uking::ai {

EnemySearchEquipItem::EnemySearchEquipItem(const InitArg& arg) : NavMove(arg) {}

EnemySearchEquipItem::~EnemySearchEquipItem() = default;

void EnemySearchEquipItem::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMove::enter_(params);
}

void EnemySearchEquipItem::leave_() {
    NavMove::leave_();
}

void EnemySearchEquipItem::loadParams_() {
    NavMove::loadParams_();
    getStaticParam(&mEquipItemSearchIdx_s, "EquipItemSearchIdx");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchDist_s, "SearchDist");
    getStaticParam(&mSearchAng_s, "SearchAng");
    getStaticParam(&mIsUseSight_s, "IsUseSight");
    getStaticParam(&mLineReachableWeaponDist_s, "LineReachableWeaponDist");
}

}  // namespace uking::ai

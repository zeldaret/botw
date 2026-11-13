#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRun.h"

namespace uking::action {

BattleCloseExplosivesAvoidRun::BattleCloseExplosivesAvoidRun(const InitArg& arg)
    : BattleCloseMoveBase(arg) {}

BattleCloseExplosivesAvoidRun::~BattleCloseExplosivesAvoidRun() = default;

void BattleCloseExplosivesAvoidRun::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveBase::enter_(params);
}

void BattleCloseExplosivesAvoidRun::leave_() {
    BattleCloseMoveBase::leave_();
}

void BattleCloseExplosivesAvoidRun::loadParams_() {
    AvoidingCloseMoveActionBase::loadParams_();
    getStaticParam(&mDamageIgnoreDist_s, "DamageIgnoreDist");
}

}  // namespace uking::action

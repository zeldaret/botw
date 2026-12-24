#include "Game/Actor/Action/actionBattleCloseGuardRun.h"

namespace uking::action {

BattleCloseGuardRun::BattleCloseGuardRun(const InitArg& arg) : BattleCloseMoveBase(arg) {}

BattleCloseGuardRun::~BattleCloseGuardRun() = default;

void BattleCloseGuardRun::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveBase::enter_(params);
}

}  // namespace uking::action

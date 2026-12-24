#include "Game/Actor/Action/actionBattleCloseMove.h"

namespace uking::action {

BattleCloseMove::BattleCloseMove(const InitArg& arg) : BattleCloseMoveBase(arg) {}

void BattleCloseMove::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveBase::enter_(params);
}

}  // namespace uking::action

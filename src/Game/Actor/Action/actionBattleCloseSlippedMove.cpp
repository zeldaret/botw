#include "Game/Actor/Action/actionBattleCloseSlippedMove.h"

namespace uking::action {

BattleCloseSlippedMove::BattleCloseSlippedMove(const InitArg& arg) : AvoidCloseMoveAcc(arg) {}

BattleCloseSlippedMove::~BattleCloseSlippedMove() = default;

bool BattleCloseSlippedMove::init_(sead::Heap* heap) {
    return AvoidCloseMoveAcc::init_(heap);
}

void BattleCloseSlippedMove::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidCloseMoveAcc::enter_(params);
}

void BattleCloseSlippedMove::leave_() {
    AvoidCloseMoveAcc::leave_();
}

void BattleCloseSlippedMove::loadParams_() {
    AvoidCloseMoveAcc::loadParams_();
}

void BattleCloseSlippedMove::calc_() {
    AvoidCloseMoveAcc::calc_();
}

}  // namespace uking::action

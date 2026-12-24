#include "Game/Actor/Action/actionBattleCloseSlippedMove.h"

namespace uking::action {

BattleCloseSlippedMove::BattleCloseSlippedMove(const InitArg& arg)
    : AvoidingCloseMoveActionWithAcc(arg) {}

BattleCloseSlippedMove::~BattleCloseSlippedMove() = default;

bool BattleCloseSlippedMove::init_(sead::Heap* heap) {
    return AvoidingCloseMoveActionWithAcc::init_(heap);
}

void BattleCloseSlippedMove::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidingCloseMoveActionWithAcc::enter_(params);
}

void BattleCloseSlippedMove::leave_() {
    AvoidingCloseMoveActionWithAcc::leave_();
}

void BattleCloseSlippedMove::loadParams_() {
    AvoidingCloseMoveActionWithAcc::loadParams_();
}

void BattleCloseSlippedMove::calc_() {
    AvoidingCloseMoveActionWithAcc::calc_();
}

}  // namespace uking::action

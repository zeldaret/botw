#include "Game/Actor/Action/actionBattleCloseSlippedWalk.h"

namespace uking::action {

BattleCloseSlippedWalk::BattleCloseSlippedWalk(const InitArg& arg) : BattleCloseSlippedMove(arg) {}

BattleCloseSlippedWalk::~BattleCloseSlippedWalk() = default;

bool BattleCloseSlippedWalk::init_(sead::Heap* heap) {
    return BattleCloseSlippedMove::init_(heap);
}

void BattleCloseSlippedWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseSlippedMove::enter_(params);
}

void BattleCloseSlippedWalk::leave_() {
    BattleCloseSlippedMove::leave_();
}

void BattleCloseSlippedWalk::loadParams_() {
    BattleCloseSlippedMove::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void BattleCloseSlippedWalk::calc_() {
    BattleCloseSlippedMove::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionBattleCloseWalk.h"

namespace uking::action {

BattleCloseWalk::BattleCloseWalk(const InitArg& arg) : BattleCloseMoveBase(arg) {}

bool BattleCloseWalk::init_(sead::Heap* heap) {
    return BattleCloseMoveBase::init_(heap);
}

void BattleCloseWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveBase::enter_(params);
}

void BattleCloseWalk::leave_() {
    BattleCloseMoveBase::leave_();
}

void BattleCloseWalk::loadParams_() {
    AvoidingCloseMoveActionBase::loadParams_();
}

void BattleCloseWalk::calc_() {
    BattleCloseMoveBase::calc_();
}

}  // namespace uking::action

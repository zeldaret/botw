#include "Game/Actor/Action/actionBattleCloseGuardWalk.h"

namespace uking::action {

BattleCloseGuardWalk::BattleCloseGuardWalk(const InitArg& arg) : BattleCloseMoveBase(arg) {}

bool BattleCloseGuardWalk::init_(sead::Heap* heap) {
    return BattleCloseMoveBase::init_(heap);
}

void BattleCloseGuardWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveBase::enter_(params);
}

void BattleCloseGuardWalk::leave_() {
    BattleCloseMoveBase::leave_();
}

void BattleCloseGuardWalk::loadParams_() {
    AvoidingCloseMoveActionBase::loadParams_();
}

void BattleCloseGuardWalk::calc_() {
    BattleCloseMoveBase::calc_();
}

}  // namespace uking::action

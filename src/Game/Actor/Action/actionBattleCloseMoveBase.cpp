#include "Game/Actor/Action/actionBattleCloseMoveBase.h"

namespace uking::action {

BattleCloseMoveBase::BattleCloseMoveBase(const InitArg& arg) : AvoidCloseMove(arg) {}

bool BattleCloseMoveBase::init_(sead::Heap* heap) {
    return AvoidCloseMove::init_(heap);
}

void BattleCloseMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidCloseMove::enter_(params);
}

void BattleCloseMoveBase::leave_() {
    AvoidCloseMove::leave_();
}

void BattleCloseMoveBase::calc_() {
    AvoidCloseMove::calc_();
}

}  // namespace uking::action

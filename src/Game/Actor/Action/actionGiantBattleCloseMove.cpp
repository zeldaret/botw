#include "Game/Actor/Action/actionGiantBattleCloseMove.h"

namespace uking::action {

GiantBattleCloseMove::GiantBattleCloseMove(const InitArg& arg) : GiantBattleCloseMoveBase(arg) {}

GiantBattleCloseMove::~GiantBattleCloseMove() = default;

bool GiantBattleCloseMove::init_(sead::Heap* heap) {
    return GiantBattleCloseMoveBase::init_(heap);
}

void GiantBattleCloseMove::enter_(ksys::act::ai::InlineParamPack* params) {
    GiantBattleCloseMoveBase::enter_(params);
}

void GiantBattleCloseMove::leave_() {
    GiantBattleCloseMoveBase::leave_();
}

void GiantBattleCloseMove::loadParams_() {
    GiantBattleCloseMoveBase::loadParams_();
}

void GiantBattleCloseMove::calc_() {
    GiantBattleCloseMoveBase::calc_();
}

}  // namespace uking::action

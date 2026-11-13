#include "Game/Actor/Action/actionGiantBattleCloseWalk.h"

namespace uking::action {

GiantBattleCloseWalk::GiantBattleCloseWalk(const InitArg& arg) : GiantBattleCloseMoveBase(arg) {}

GiantBattleCloseWalk::~GiantBattleCloseWalk() = default;

bool GiantBattleCloseWalk::init_(sead::Heap* heap) {
    return GiantBattleCloseMoveBase::init_(heap);
}

void GiantBattleCloseWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    GiantBattleCloseMoveBase::enter_(params);
}

void GiantBattleCloseWalk::leave_() {
    GiantBattleCloseMoveBase::leave_();
}

void GiantBattleCloseWalk::loadParams_() {
    GiantBattleCloseMoveBase::loadParams_();
}

void GiantBattleCloseWalk::calc_() {
    GiantBattleCloseMoveBase::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionGiantEnemyWalk.h"

namespace uking::action {

GiantEnemyWalk::GiantEnemyWalk(const InitArg& arg) : GiantEnemyMoveBase(arg) {}

GiantEnemyWalk::~GiantEnemyWalk() = default;

bool GiantEnemyWalk::init_(sead::Heap* heap) {
    return GiantEnemyMoveBase::init_(heap);
}

void GiantEnemyWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    GiantEnemyMoveBase::enter_(params);
}

void GiantEnemyWalk::leave_() {
    GiantEnemyMoveBase::leave_();
}

void GiantEnemyWalk::loadParams_() {
    GiantEnemyMoveBase::loadParams_();
}

void GiantEnemyWalk::calc_() {
    GiantEnemyMoveBase::calc_();
}

}  // namespace uking::action

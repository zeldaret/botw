#include "Game/Actor/Action/actionGiantEnemyMoveBase.h"

namespace uking::action {

GiantEnemyMoveBase::GiantEnemyMoveBase(const InitArg& arg) : MoveBase(arg) {}

GiantEnemyMoveBase::~GiantEnemyMoveBase() = default;

bool GiantEnemyMoveBase::init_(sead::Heap* heap) {
    return MoveBase::init_(heap);
}

void GiantEnemyMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    MoveBase::enter_(params);
}

void GiantEnemyMoveBase::leave_() {
    MoveBase::leave_();
}

void GiantEnemyMoveBase::loadParams_() {
    MoveBase::loadParams_();
    getStaticParam(&mVibrationPower_s, "VibrationPower");
}

void GiantEnemyMoveBase::calc_() {
    MoveBase::calc_();
}

}  // namespace uking::action

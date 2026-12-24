#include "Game/Actor/Action/actionGiantNavMeshMoveBase.h"

namespace uking::action {

GiantNavMeshMoveBase::GiantNavMeshMoveBase(const InitArg& arg) : NavMeshMoveBase(arg) {}

GiantNavMeshMoveBase::~GiantNavMeshMoveBase() = default;

bool GiantNavMeshMoveBase::init_(sead::Heap* heap) {
    return NavMeshMoveBase::init_(heap);
}

void GiantNavMeshMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMeshMoveBase::enter_(params);
}

void GiantNavMeshMoveBase::leave_() {
    NavMeshMoveBase::leave_();
}

void GiantNavMeshMoveBase::loadParams_() {
    NavMeshMoveBase::loadParams_();
    getStaticParam(&mVibrationPower_s, "VibrationPower");
}

void GiantNavMeshMoveBase::calc_() {
    NavMeshMoveBase::calc_();
}

}  // namespace uking::action

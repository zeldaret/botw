#include "Game/Actor/Action/actionGiantNavMeshWalk.h"

namespace uking::action {

GiantNavMeshWalk::GiantNavMeshWalk(const InitArg& arg) : GiantNavMeshMoveBase(arg) {}

GiantNavMeshWalk::~GiantNavMeshWalk() = default;

bool GiantNavMeshWalk::init_(sead::Heap* heap) {
    return GiantNavMeshMoveBase::init_(heap);
}

void GiantNavMeshWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    GiantNavMeshMoveBase::enter_(params);
}

void GiantNavMeshWalk::leave_() {
    GiantNavMeshMoveBase::leave_();
}

void GiantNavMeshWalk::loadParams_() {
    GiantNavMeshMoveBase::loadParams_();
}

void GiantNavMeshWalk::calc_() {
    GiantNavMeshMoveBase::calc_();
}

}  // namespace uking::action

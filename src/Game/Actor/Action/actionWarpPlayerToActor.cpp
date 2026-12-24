#include "Game/Actor/Action/actionWarpPlayerToActor.h"

namespace uking::action {

WarpPlayerToActor::WarpPlayerToActor(const InitArg& arg) : DemoWarpPlayerBase(arg) {}

WarpPlayerToActor::~WarpPlayerToActor() = default;

bool WarpPlayerToActor::init_(sead::Heap* heap) {
    return DemoWarpPlayerBase::init_(heap);
}

void WarpPlayerToActor::enter_(ksys::act::ai::InlineParamPack* params) {
    DemoWarpPlayerBase::enter_(params);
}

void WarpPlayerToActor::leave_() {
    DemoWarpPlayerBase::leave_();
}

void WarpPlayerToActor::loadParams_() {
    DemoWarpPlayerBase::loadParams_();
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mRotToVec3f_d, "RotToVec3f");
    getDynamicParam(&mRelativeDist_d, "RelativeDist");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mOnGround_d, "OnGround");
    getDynamicParam(&mGameDataVec3fRotDir_d, "GameDataVec3fRotDir");
    getDynamicParam(&mIsOffsetBaseTargetActor_d, "IsOffsetBaseTargetActor");
}

void WarpPlayerToActor::calc_() {
    DemoWarpPlayerBase::calc_();
}

}  // namespace uking::action

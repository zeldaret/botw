#include "Game/Actor/AI/aiCircleMoveInWater.h"

namespace uking::ai {

CircleMoveInWater::CircleMoveInWater(const InitArg& arg) : CircleMoveChangeHeight(arg) {}

CircleMoveInWater::~CircleMoveInWater() = default;

bool CircleMoveInWater::init_(sead::Heap* heap) {
    return CircleMoveChangeHeight::init_(heap);
}

void CircleMoveInWater::enter_(ksys::act::ai::InlineParamPack* params) {
    CircleMoveChangeHeight::enter_(params);
}

void CircleMoveInWater::leave_() {
    CircleMoveChangeHeight::leave_();
}

void CircleMoveInWater::loadParams_() {
    CircleMoveChangeHeight::loadParams_();
    getStaticParam(&mAllowMoveWaterDepth_s, "AllowMoveWaterDepth");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai

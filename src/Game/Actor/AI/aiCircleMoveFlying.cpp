#include "Game/Actor/AI/aiCircleMoveFlying.h"

namespace uking::ai {

CircleMoveFlying::CircleMoveFlying(const InitArg& arg) : CircleMoveChangeHeight(arg) {}

CircleMoveFlying::~CircleMoveFlying() = default;

bool CircleMoveFlying::init_(sead::Heap* heap) {
    return CircleMoveChangeHeight::init_(heap);
}

void CircleMoveFlying::enter_(ksys::act::ai::InlineParamPack* params) {
    CircleMoveChangeHeight::enter_(params);
}

void CircleMoveFlying::leave_() {
    CircleMoveChangeHeight::leave_();
}

void CircleMoveFlying::loadParams_() {
    CircleMoveChangeHeight::loadParams_();
    getStaticParam(&mIsCheckSafetyAreaRadius_s, "IsCheckSafetyAreaRadius");
    getStaticParam(&mIsUseHomePos_s, "IsUseHomePos");
}

}  // namespace uking::ai

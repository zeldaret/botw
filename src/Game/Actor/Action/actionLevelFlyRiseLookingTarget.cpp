#include "Game/Actor/Action/actionLevelFlyRiseLookingTarget.h"

namespace uking::action {

LevelFlyRiseLookingTarget::LevelFlyRiseLookingTarget(const InitArg& arg)
    : LevelFlyToTgtHeight(arg) {}

LevelFlyRiseLookingTarget::~LevelFlyRiseLookingTarget() = default;

bool LevelFlyRiseLookingTarget::init_(sead::Heap* heap) {
    return LevelFlyToTgtHeight::init_(heap);
}

void LevelFlyRiseLookingTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    LevelFlyToTgtHeight::enter_(params);
}

void LevelFlyRiseLookingTarget::leave_() {
    LevelFlyToTgtHeight::leave_();
}

void LevelFlyRiseLookingTarget::loadParams_() {
    LevelFlyToTgtHeight::loadParams_();
}

void LevelFlyRiseLookingTarget::calc_() {
    LevelFlyToTgtHeight::calc_();
}

}  // namespace uking::action

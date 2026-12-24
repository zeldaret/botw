#include "Game/Actor/Action/actionLevelFlyLookDownToTgtHeight.h"

namespace uking::action {

LevelFlyLookDownToTgtHeight::LevelFlyLookDownToTgtHeight(const InitArg& arg)
    : LevelFlyToTgtHeight(arg) {}

LevelFlyLookDownToTgtHeight::~LevelFlyLookDownToTgtHeight() = default;

bool LevelFlyLookDownToTgtHeight::init_(sead::Heap* heap) {
    return LevelFlyToTgtHeight::init_(heap);
}

void LevelFlyLookDownToTgtHeight::enter_(ksys::act::ai::InlineParamPack* params) {
    LevelFlyToTgtHeight::enter_(params);
}

void LevelFlyLookDownToTgtHeight::leave_() {
    LevelFlyToTgtHeight::leave_();
}

void LevelFlyLookDownToTgtHeight::loadParams_() {
    LevelFlyToTgtHeight::loadParams_();
}

void LevelFlyLookDownToTgtHeight::calc_() {
    LevelFlyToTgtHeight::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionLevelFlyToTgtHeight.h"

namespace uking::action {

LevelFlyToTgtHeight::LevelFlyToTgtHeight(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LevelFlyToTgtHeight::~LevelFlyToTgtHeight() = default;

bool LevelFlyToTgtHeight::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LevelFlyToTgtHeight::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void LevelFlyToTgtHeight::leave_() {
    ksys::act::ai::Action::leave_();
}

void LevelFlyToTgtHeight::loadParams_() {
    getStaticParam(&mHeight_s, "Height");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LevelFlyToTgtHeight::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

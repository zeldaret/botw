#include "Game/Actor/Action/actionAvoidCloseMoveBase.h"

namespace uking::action {

AvoidCloseMoveBase::AvoidCloseMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AvoidCloseMoveBase::~AvoidCloseMoveBase() = default;

bool AvoidCloseMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AvoidCloseMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void AvoidCloseMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void AvoidCloseMoveBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void AvoidCloseMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

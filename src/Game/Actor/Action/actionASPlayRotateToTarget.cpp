#include "Game/Actor/Action/actionASPlayRotateToTarget.h"

namespace uking::action {

ASPlayRotateToTarget::ASPlayRotateToTarget(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ASPlayRotateToTarget::~ASPlayRotateToTarget() = default;

bool ASPlayRotateToTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ASPlayRotateToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ASPlayRotateToTarget::leave_() {
    ksys::act::ai::Action::leave_();
}

void ASPlayRotateToTarget::loadParams_() {
    getStaticParam(&mAngSpd_s, "AngSpd");
    getStaticParam(&mIsJumpType_s, "IsJumpType");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
}

void ASPlayRotateToTarget::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionFollowIgniteToBonePos.h"

namespace uking::action {

FollowIgniteToBonePos::FollowIgniteToBonePos(const InitArg& arg) : ASPlayRotateToTarget(arg) {}

FollowIgniteToBonePos::~FollowIgniteToBonePos() = default;

bool FollowIgniteToBonePos::init_(sead::Heap* heap) {
    return ASPlayRotateToTarget::init_(heap);
}

void FollowIgniteToBonePos::enter_(ksys::act::ai::InlineParamPack* params) {
    ASPlayRotateToTarget::enter_(params);
}

void FollowIgniteToBonePos::leave_() {
    ASPlayRotateToTarget::leave_();
}

void FollowIgniteToBonePos::loadParams_() {
    ASPlayRotateToTarget::loadParams_();
    getStaticParam(&mLocalOffSetX_s, "LocalOffSetX");
    getStaticParam(&mLocalOffSetY_s, "LocalOffSetY");
    getStaticParam(&mLocalOffSetZ_s, "LocalOffSetZ");
    getStaticParam(&mIsIgnitePosYZero_s, "IsIgnitePosYZero");
    getStaticParam(&mBoneName_s, "BoneName");
}

void FollowIgniteToBonePos::calc_() {
    ASPlayRotateToTarget::calc_();
}

}  // namespace uking::action

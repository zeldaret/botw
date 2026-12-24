#include "Game/Actor/Action/actionFollowAttack.h"

namespace uking::action {

FollowAttack::FollowAttack(const InitArg& arg) : ASPlayRotateToTarget(arg) {}

FollowAttack::~FollowAttack() = default;

bool FollowAttack::init_(sead::Heap* heap) {
    return ASPlayRotateToTarget::init_(heap);
}

void FollowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ASPlayRotateToTarget::enter_(params);
}

void FollowAttack::leave_() {
    ASPlayRotateToTarget::leave_();
}

void FollowAttack::loadParams_() {
    ASPlayRotateToTarget::loadParams_();
    getStaticParam(&mForceKillMode_s, "ForceKillMode");
    getStaticParam(&mIsRodDirHosei_s, "IsRodDirHosei");
}

void FollowAttack::calc_() {
    ASPlayRotateToTarget::calc_();
}

}  // namespace uking::action

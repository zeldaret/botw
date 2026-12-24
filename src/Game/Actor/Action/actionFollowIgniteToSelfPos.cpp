#include "Game/Actor/Action/actionFollowIgniteToSelfPos.h"

namespace uking::action {

FollowIgniteToSelfPos::FollowIgniteToSelfPos(const InitArg& arg) : ASPlayRotateToTarget(arg) {}

FollowIgniteToSelfPos::~FollowIgniteToSelfPos() = default;

bool FollowIgniteToSelfPos::init_(sead::Heap* heap) {
    return ASPlayRotateToTarget::init_(heap);
}

void FollowIgniteToSelfPos::enter_(ksys::act::ai::InlineParamPack* params) {
    ASPlayRotateToTarget::enter_(params);
}

void FollowIgniteToSelfPos::leave_() {
    ASPlayRotateToTarget::leave_();
}

void FollowIgniteToSelfPos::loadParams_() {
    ASPlayRotateToTarget::loadParams_();
}

void FollowIgniteToSelfPos::calc_() {
    ASPlayRotateToTarget::calc_();
}

}  // namespace uking::action

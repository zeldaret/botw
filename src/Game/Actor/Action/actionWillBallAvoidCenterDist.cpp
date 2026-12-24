#include "Game/Actor/Action/actionWillBallAvoidCenterDist.h"

namespace uking::action {

WillBallAvoidCenterDist::WillBallAvoidCenterDist(const InitArg& arg) : WillBallMove(arg) {}

WillBallAvoidCenterDist::~WillBallAvoidCenterDist() = default;

bool WillBallAvoidCenterDist::init_(sead::Heap* heap) {
    return WillBallMove::init_(heap);
}

void WillBallAvoidCenterDist::enter_(ksys::act::ai::InlineParamPack* params) {
    WillBallMove::enter_(params);
}

void WillBallAvoidCenterDist::leave_() {
    WillBallMove::leave_();
}

void WillBallAvoidCenterDist::loadParams_() {
    WillBallMove::loadParams_();
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mMaxDist_s, "MaxDist");
    getStaticParam(&mMiddleDist_s, "MiddleDist");
    getDynamicParam(&mCenterPos_d, "CenterPos");
}

void WillBallAvoidCenterDist::calc_() {
    WillBallMove::calc_();
}

}  // namespace uking::action

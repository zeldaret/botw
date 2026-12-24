#include "Game/Actor/Action/actionWillBallAttack.h"

namespace uking::action {

WillBallAttack::WillBallAttack(const InitArg& arg) : WillBallMove(arg) {}

WillBallAttack::~WillBallAttack() = default;

bool WillBallAttack::init_(sead::Heap* heap) {
    return WillBallMove::init_(heap);
}

void WillBallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    WillBallMove::enter_(params);
}

void WillBallAttack::leave_() {
    WillBallMove::leave_();
}

void WillBallAttack::loadParams_() {
    WillBallMove::loadParams_();
    getStaticParam(&mReactionLevel_s, "ReactionLevel");
    getStaticParam(&mIsAbleGuard_s, "IsAbleGuard");
}

void WillBallAttack::calc_() {
    WillBallMove::calc_();
}

}  // namespace uking::action

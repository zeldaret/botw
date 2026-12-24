#include "Game/Actor/Action/actionGelJump.h"

namespace uking::action {

GelJump::GelJump(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GelJump::~GelJump() = default;

bool GelJump::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GelJump::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void GelJump::leave_() {
    ksys::act::ai::Action::leave_();
}

void GelJump::loadParams_() {
    getStaticParam(&mJumpNum_s, "JumpNum");
    getStaticParam(&mMoveBoneRotRatio_s, "MoveBoneRotRatio");
    getStaticParam(&mMoveBoneRotSpeedMin_s, "MoveBoneRotSpeedMin");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GelJump::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

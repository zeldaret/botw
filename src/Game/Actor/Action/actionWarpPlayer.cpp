#include "Game/Actor/Action/actionWarpPlayer.h"

namespace uking::action {

WarpPlayer::WarpPlayer(const InitArg& arg) : DemoWarpPlayerBase(arg) {}

WarpPlayer::~WarpPlayer() = default;

bool WarpPlayer::init_(sead::Heap* heap) {
    return DemoWarpPlayerBase::init_(heap);
}

void WarpPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    DemoWarpPlayerBase::enter_(params);
}

void WarpPlayer::leave_() {
    DemoWarpPlayerBase::leave_();
}

void WarpPlayer::loadParams_() {
    DemoWarpPlayerBase::loadParams_();
    getDynamicParam(&mWarpDestMapName_d, "WarpDestMapName");
    getDynamicParam(&mWarpDestPosName_d, "WarpDestPosName");
}

void WarpPlayer::calc_() {
    DemoWarpPlayerBase::calc_();
}

}  // namespace uking::action

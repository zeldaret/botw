#include "Game/Actor/Action/actionRailMove.h"

namespace uking::action {

RailMove::RailMove(const InitArg& arg) : DestPosMoveBase(arg) {}

RailMove::~RailMove() = default;

bool RailMove::init_(sead::Heap* heap) {
    return DestPosMoveBase::init_(heap);
}

void RailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    DestPosMoveBase::enter_(params);
}

void RailMove::leave_() {
    DestPosMoveBase::leave_();
}

void RailMove::loadParams_() {
    DestPosMoveBase::loadParams_();
    getDynamicParam(&mRailName_d, "RailName");
}

void RailMove::calc_() {
    DestPosMoveBase::calc_();
}

}  // namespace uking::action

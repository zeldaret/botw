#include "Game/Actor/Action/actionAvoidCloseMove.h"

namespace uking::action {

AvoidCloseMove::AvoidCloseMove(const InitArg& arg) : AvoidCloseMoveBase(arg) {}

AvoidCloseMove::~AvoidCloseMove() = default;

bool AvoidCloseMove::init_(sead::Heap* heap) {
    return AvoidCloseMoveBase::init_(heap);
}

void AvoidCloseMove::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidCloseMoveBase::enter_(params);
}

void AvoidCloseMove::leave_() {
    AvoidCloseMoveBase::leave_();
}

void AvoidCloseMove::loadParams_() {
    AvoidCloseMoveBase::loadParams_();
}

void AvoidCloseMove::calc_() {
    AvoidCloseMoveBase::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionNoticeTurn.h"

namespace uking::action {

NoticeTurn::NoticeTurn(const InitArg& arg) : ASPlayRotateToTarget(arg) {}

NoticeTurn::~NoticeTurn() = default;

bool NoticeTurn::init_(sead::Heap* heap) {
    return ASPlayRotateToTarget::init_(heap);
}

void NoticeTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    ASPlayRotateToTarget::enter_(params);
}

void NoticeTurn::leave_() {
    ASPlayRotateToTarget::leave_();
}

void NoticeTurn::loadParams_() {
    ASPlayRotateToTarget::loadParams_();
    getStaticParam(&mNoDoubleNoticeTime_s, "NoDoubleNoticeTime");
}

void NoticeTurn::calc_() {
    ASPlayRotateToTarget::calc_();
}

}  // namespace uking::action

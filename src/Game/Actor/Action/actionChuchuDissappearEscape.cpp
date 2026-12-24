#include "Game/Actor/Action/actionChuchuDissappearEscape.h"

namespace uking::action {

ChuchuDissappearEscape::ChuchuDissappearEscape(const InitArg& arg) : Disappear(arg) {}

ChuchuDissappearEscape::~ChuchuDissappearEscape() = default;

bool ChuchuDissappearEscape::init_(sead::Heap* heap) {
    return Disappear::init_(heap);
}

void ChuchuDissappearEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    Disappear::enter_(params);
}

void ChuchuDissappearEscape::leave_() {
    Disappear::leave_();
}

void ChuchuDissappearEscape::loadParams_() {
    Disappear::loadParams_();
}

void ChuchuDissappearEscape::calc_() {
    Disappear::calc_();
}

}  // namespace uking::action

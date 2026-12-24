#include "Game/Actor/Action/actionGiantOneHandPunchWithLegTurn.h"

namespace uking::action {

GiantOneHandPunchWithLegTurn::GiantOneHandPunchWithLegTurn(const InitArg& arg)
    : OneHandAttackWithLegTurn(arg) {}

GiantOneHandPunchWithLegTurn::~GiantOneHandPunchWithLegTurn() = default;

bool GiantOneHandPunchWithLegTurn::init_(sead::Heap* heap) {
    return OneHandAttackWithLegTurn::init_(heap);
}

void GiantOneHandPunchWithLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    OneHandAttackWithLegTurn::enter_(params);
}

void GiantOneHandPunchWithLegTurn::leave_() {
    OneHandAttackWithLegTurn::leave_();
}

void GiantOneHandPunchWithLegTurn::loadParams_() {
    OneHandAttackWithLegTurn::loadParams_();
    // FIXME: CALL sub_7100704D84 @ 0x7100704d84
}

void GiantOneHandPunchWithLegTurn::calc_() {
    OneHandAttackWithLegTurn::calc_();
}

}  // namespace uking::action

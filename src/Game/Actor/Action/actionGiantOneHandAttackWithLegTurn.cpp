#include "Game/Actor/Action/actionGiantOneHandAttackWithLegTurn.h"

namespace uking::action {

GiantOneHandAttackWithLegTurn::GiantOneHandAttackWithLegTurn(const InitArg& arg)
    : OneHandAttackWithLegTurn(arg) {}

GiantOneHandAttackWithLegTurn::~GiantOneHandAttackWithLegTurn() = default;

bool GiantOneHandAttackWithLegTurn::init_(sead::Heap* heap) {
    return OneHandAttackWithLegTurn::init_(heap);
}

void GiantOneHandAttackWithLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    OneHandAttackWithLegTurn::enter_(params);
}

void GiantOneHandAttackWithLegTurn::leave_() {
    OneHandAttackWithLegTurn::leave_();
}

void GiantOneHandAttackWithLegTurn::loadParams_() {
    OneHandAttackWithLegTurn::loadParams_();
    // FIXME: CALL sub_71007050F0 @ 0x71007050f0
}

void GiantOneHandAttackWithLegTurn::calc_() {
    OneHandAttackWithLegTurn::calc_();
}

}  // namespace uking::action

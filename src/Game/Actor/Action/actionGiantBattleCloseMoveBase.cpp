#include "Game/Actor/Action/actionGiantBattleCloseMoveBase.h"

namespace uking::action {

GiantBattleCloseMoveBase::GiantBattleCloseMoveBase(const InitArg& arg) : BattleCloseMoveBase(arg) {}

GiantBattleCloseMoveBase::~GiantBattleCloseMoveBase() = default;

bool GiantBattleCloseMoveBase::init_(sead::Heap* heap) {
    return BattleCloseMoveBase::init_(heap);
}

void GiantBattleCloseMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseMoveBase::enter_(params);
}

void GiantBattleCloseMoveBase::leave_() {
    BattleCloseMoveBase::leave_();
}

void GiantBattleCloseMoveBase::loadParams_() {
    AvoidingCloseMoveActionBase::loadParams_();
    getStaticParam(&mVibrationPower_s, "VibrationPower");
}

void GiantBattleCloseMoveBase::calc_() {
    BattleCloseMoveBase::calc_();
}

}  // namespace uking::action

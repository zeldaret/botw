#include "Game/Actor/Action/actionBattleCloseMoveBase.h"

namespace uking::action {

BattleCloseMoveBase::BattleCloseMoveBase(const InitArg& arg) : AvoidingCloseMoveActionBase(arg) {}

bool BattleCloseMoveBase::init_(sead::Heap* heap) {
    return AvoidingCloseMoveActionBase::init_(heap);
}

void BattleCloseMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidingCloseMoveActionBase::enter_(params);
}

void BattleCloseMoveBase::leave_() {
    AvoidingCloseMoveActionBase::leave_();
}

void BattleCloseMoveBase::calc_() {
    AvoidingCloseMoveActionBase::calc_();
}

}  // namespace uking::action

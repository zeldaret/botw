#include "Game/Actor/Action/actionEnemyFortressChatTurn.h"

namespace uking::action {

EnemyFortressChatTurn::EnemyFortressChatTurn(const InitArg& arg)
    : EnemyFortressChatSendMessageBase(arg) {}

EnemyFortressChatTurn::~EnemyFortressChatTurn() = default;

bool EnemyFortressChatTurn::init_(sead::Heap* heap) {
    return EnemyFortressChatSendMessageBase::init_(heap);
}

void EnemyFortressChatTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyFortressChatSendMessageBase::enter_(params);
}

void EnemyFortressChatTurn::leave_() {
    EnemyFortressChatSendMessageBase::leave_();
}

void EnemyFortressChatTurn::loadParams_() {
    EnemyFortressChatSendMessageBase::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void EnemyFortressChatTurn::calc_() {
    EnemyFortressChatSendMessageBase::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionOneHandAttackWithLegTurn.h"

namespace uking::action {

OneHandAttackWithLegTurn::OneHandAttackWithLegTurn(const InitArg& arg) : AttackWithAS(arg) {}

OneHandAttackWithLegTurn::~OneHandAttackWithLegTurn() = default;

bool OneHandAttackWithLegTurn::init_(sead::Heap* heap) {
    return AttackWithAS::init_(heap);
}

void OneHandAttackWithLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    AttackWithAS::enter_(params);
}

void OneHandAttackWithLegTurn::leave_() {
    AttackWithAS::leave_();
}

void OneHandAttackWithLegTurn::loadParams_() {
    AttackWithAS::loadParams_();
    getStaticParam(&mTraceLRAngleMax_s, "TraceLRAngleMax");
    getStaticParam(&mTraceLRAngleMin_s, "TraceLRAngleMin");
    getStaticParam(&mTraceDistFar_s, "TraceDistFar");
    getStaticParam(&mTraceDistNear_s, "TraceDistNear");
    getStaticParam(&mShoulderBoneName_s, "ShoulderBoneName");
    getStaticParam(&mRotOffsetMin_s, "RotOffsetMin");
    getStaticParam(&mRotOffsetMax_s, "RotOffsetMax");
    getStaticParam(&mBaseTargetPos_s, "BaseTargetPos");
}

void OneHandAttackWithLegTurn::calc_() {
    AttackWithAS::calc_();
}

}  // namespace uking::action

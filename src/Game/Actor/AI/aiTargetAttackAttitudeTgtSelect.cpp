#include "Game/Actor/AI/aiTargetAttackAttitudeTgtSelect.h"

namespace uking::ai {

TargetAttackAttitudeTgtSelect::TargetAttackAttitudeTgtSelect(const InitArg& arg)
    : TargetAttackAttitudeSelect(arg) {}

TargetAttackAttitudeTgtSelect::~TargetAttackAttitudeTgtSelect() = default;

void TargetAttackAttitudeTgtSelect::loadParams_() {
    TargetAttackAttitudeSelect::loadParams_();
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai

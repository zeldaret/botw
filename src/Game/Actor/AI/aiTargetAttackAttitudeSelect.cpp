#include "Game/Actor/AI/aiTargetAttackAttitudeSelect.h"

namespace uking::ai {

TargetAttackAttitudeSelect::TargetAttackAttitudeSelect(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

TargetAttackAttitudeSelect::~TargetAttackAttitudeSelect() = default;

void TargetAttackAttitudeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void TargetAttackAttitudeSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetAttackAttitudeSelect::loadParams_() {}

}  // namespace uking::ai

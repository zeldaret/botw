#include "Game/Actor/AI/aiTargetGroundSelect.h"

namespace uking::ai {

TargetGroundSelect::TargetGroundSelect(const InitArg& arg) : TargetInAreaSelect(arg) {}

TargetGroundSelect::~TargetGroundSelect() = default;

bool TargetGroundSelect::init_(sead::Heap* heap) {
    return TargetInAreaSelect::init_(heap);
}

void TargetGroundSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetInAreaSelect::enter_(params);
}

void TargetGroundSelect::leave_() {
    TargetInAreaSelect::leave_();
}

void TargetGroundSelect::loadParams_() {
    TargetInAreaSelect::loadParams_();
    getStaticParam(&mHeight_s, "Height");
}

}  // namespace uking::ai

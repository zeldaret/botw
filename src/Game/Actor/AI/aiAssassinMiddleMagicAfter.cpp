#include "Game/Actor/AI/aiAssassinMiddleMagicAfter.h"

namespace uking::ai {

AssassinMiddleMagicAfter::AssassinMiddleMagicAfter(const InitArg& arg) : TargetGroundSelect(arg) {}

AssassinMiddleMagicAfter::~AssassinMiddleMagicAfter() = default;

bool AssassinMiddleMagicAfter::init_(sead::Heap* heap) {
    return TargetGroundSelect::init_(heap);
}

void AssassinMiddleMagicAfter::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetGroundSelect::enter_(params);
}

void AssassinMiddleMagicAfter::leave_() {
    TargetGroundSelect::leave_();
}

void AssassinMiddleMagicAfter::loadParams_() {
    TargetGroundSelect::loadParams_();
    getAITreeVariable(&mIsInterseptAttack_a, "IsInterseptAttack");
}

}  // namespace uking::ai

#include "Game/Actor/AI/aiSandwormNormal.h"

namespace uking::ai {

SandwormNormal::SandwormNormal(const InitArg& arg) : AwnSealEnemyNormal(arg) {}

SandwormNormal::~SandwormNormal() = default;

bool SandwormNormal::init_(sead::Heap* heap) {
    return AwnSealEnemyNormal::init_(heap);
}

void SandwormNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    AwnSealEnemyNormal::enter_(params);
}

void SandwormNormal::leave_() {
    AwnSealEnemyNormal::leave_();
}

void SandwormNormal::loadParams_() {
    AwnSealEnemyNormal::loadParams_();
}

}  // namespace uking::ai

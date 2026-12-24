#include "Game/Actor/AI/aiAwnSealEnemyNormal.h"

namespace uking::ai {

AwnSealEnemyNormal::AwnSealEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

AwnSealEnemyNormal::~AwnSealEnemyNormal() = default;

bool AwnSealEnemyNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void AwnSealEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void AwnSealEnemyNormal::leave_() {
    EnemyNormal::leave_();
}

void AwnSealEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mSealedSight_s, "SealedSight");
    getStaticParam(&mSealedHearing_s, "SealedHearing");
    getStaticParam(&mSealedTerror_s, "SealedTerror");
    getStaticParam(&mSealedWorry_s, "SealedWorry");
}

}  // namespace uking::ai

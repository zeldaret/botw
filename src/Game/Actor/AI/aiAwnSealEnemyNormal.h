#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AwnSealEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(AwnSealEnemyNormal, EnemyNormal)
public:
    explicit AwnSealEnemyNormal(const InitArg& arg);
    ~AwnSealEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x3d0
    const bool* mSealedSight_s{};
    // static_param at offset 0x3d8
    const bool* mSealedHearing_s{};
    // static_param at offset 0x3e0
    const bool* mSealedTerror_s{};
    // static_param at offset 0x3e8
    const bool* mSealedWorry_s{};
};

}  // namespace uking::ai

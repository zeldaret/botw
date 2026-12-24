#pragma once

#include "Game/Actor/AI/aiAwnSealEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SandwormNormal : public AwnSealEnemyNormal {
    SEAD_RTTI_OVERRIDE(SandwormNormal, AwnSealEnemyNormal)
public:
    explicit SandwormNormal(const InitArg& arg);
    ~SandwormNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
};

}  // namespace uking::ai

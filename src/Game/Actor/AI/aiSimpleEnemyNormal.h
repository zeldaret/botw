#pragma once

#include "Game/Actor/AI/aiEnemyNormal.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleEnemyNormal : public EnemyNormal {
    SEAD_RTTI_OVERRIDE(SimpleEnemyNormal, EnemyNormal)
public:
    explicit SimpleEnemyNormal(const InitArg& arg);
    ~SimpleEnemyNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
};

// KSYS_CHECK_SIZE_NX150(SimpleEnemyNormal, 0x3d0);

}  // namespace uking::ai

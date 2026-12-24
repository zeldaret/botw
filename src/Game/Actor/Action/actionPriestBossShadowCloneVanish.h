#pragma once

#include "Game/Actor/Action/actionPriestBoss.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PriestBossShadowCloneVanish : public PriestBoss {
    SEAD_RTTI_OVERRIDE(PriestBossShadowCloneVanish, PriestBoss)
public:
    explicit PriestBossShadowCloneVanish(const InitArg& arg);
    ~PriestBossShadowCloneVanish() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x28
    const float* mDelayFrames_s{};
};

}  // namespace uking::action

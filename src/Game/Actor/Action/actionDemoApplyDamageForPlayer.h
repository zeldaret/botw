#pragma once

#include "Game/Actor/Action/actionDemoApplyDamage.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DemoApplyDamageForPlayer : public DemoApplyDamage {
    SEAD_RTTI_OVERRIDE(DemoApplyDamageForPlayer, DemoApplyDamage)
public:
    explicit DemoApplyDamageForPlayer(const InitArg& arg);
    ~DemoApplyDamageForPlayer() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
};

}  // namespace uking::action

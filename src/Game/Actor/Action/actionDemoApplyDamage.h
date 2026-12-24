#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DemoApplyDamage : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoApplyDamage, ksys::act::ai::Action)
public:
    explicit DemoApplyDamage(const InitArg& arg);
    ~DemoApplyDamage() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
    // dynamic_param at offset 0x20
    int* mValue_d{};
};

}  // namespace uking::action

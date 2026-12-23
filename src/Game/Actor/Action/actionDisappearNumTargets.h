#pragma once

#include "KingSystem/ActorSystem/actAction.h"

namespace uking::action {

class DisappearNumTargets : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DisappearNumTargets, ksys::act::ai::Action)
public:
    explicit DisappearNumTargets(const InitArg& arg);
    ~DisappearNumTargets() override;

    bool init_(sead::Heap* heap) override;
    void loadParams_() override;

protected:
};

}  // namespace uking::action

#pragma once

#include "Game/Actor/Action/actionRagdollWithAS.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LandRagdoll : public RagdollWithAS {
    SEAD_RTTI_OVERRIDE(LandRagdoll, RagdollWithAS)
public:
    explicit LandRagdoll(const InitArg& arg);
    ~LandRagdoll() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

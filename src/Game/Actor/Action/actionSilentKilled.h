#pragma once

#include "Game/Actor/Action/actionRagdollWithAS.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SilentKilled : public RagdollWithAS {
    SEAD_RTTI_OVERRIDE(SilentKilled, RagdollWithAS)
public:
    explicit SilentKilled(const InitArg& arg);
    ~SilentKilled() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

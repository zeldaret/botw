#pragma once

#include "Game/Actor/AI/aiSeqTwoLineReachableAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqTwoLineReachableTargetAction : public SeqTwoLineReachableAction {
    SEAD_RTTI_OVERRIDE(SeqTwoLineReachableTargetAction, SeqTwoLineReachableAction)
public:
    explicit SeqTwoLineReachableTargetAction(const InitArg& arg);
    ~SeqTwoLineReachableTargetAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
};

}  // namespace uking::ai

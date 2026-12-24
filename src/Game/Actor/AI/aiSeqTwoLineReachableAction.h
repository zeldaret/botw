#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqTwoLineReachableAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SeqTwoLineReachableAction, ksys::act::ai::Ai)
public:
    explicit SeqTwoLineReachableAction(const InitArg& arg);
    ~SeqTwoLineReachableAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mReachableCheckType1_s{};
    // static_param at offset 0x40
    const int* mReachableCheckType2_s{};
};

}  // namespace uking::ai

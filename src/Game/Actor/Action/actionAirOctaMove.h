#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AirOctaMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AirOctaMove, ksys::act::ai::Action)
public:
    explicit AirOctaMove(const InitArg& arg);
    ~AirOctaMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mAmplitude_s{};
    // static_param at offset 0x28
    const float* mGoalDistance_s{};
    // static_param at offset 0x30
    const bool* mGoalInSuccessEnd_s{};
    // aitree_variable at offset 0x38
    void* mAirOctaDataMgr_a{};
};

}  // namespace uking::action

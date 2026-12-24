#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LastBossSwordWhirlSlashCharge : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LastBossSwordWhirlSlashCharge, ksys::act::ai::Action)
public:
    explicit LastBossSwordWhirlSlashCharge(const InitArg& arg);
    ~LastBossSwordWhirlSlashCharge() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mChargeTime_s{};
    // static_param at offset 0x28
    const float* mInitSpeed_s{};
    // dynamic_param at offset 0x30
    sead::Vector3f* mTargetPos_d{};
};

}  // namespace uking::action

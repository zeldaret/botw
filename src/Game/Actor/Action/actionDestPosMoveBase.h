#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DestPosMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DestPosMoveBase, ksys::act::ai::Action)
public:
    explicit DestPosMoveBase(const InitArg& arg);
    ~DestPosMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // FIXME: remove this
    u8 pad_0x20[0x8];
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // dynamic_param at offset 0x30
    int* mASSlot_d{};
    // dynamic_param at offset 0x38
    int* mSequenceBank_d{};
    // dynamic_param at offset 0x40
    bool* mIsIgnoreSame_d{};
    // dynamic_param at offset 0x48
    sead::SafeString mASName_d{};
};

}  // namespace uking::action

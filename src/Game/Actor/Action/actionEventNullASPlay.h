#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EventNullASPlay : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventNullASPlay, ksys::act::ai::Action)
public:
    explicit EventNullASPlay(const InitArg& arg);
    ~EventNullASPlay() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mASSlot_d{};
    // dynamic_param at offset 0x28
    int* mSequenceBank_d{};
    // dynamic_param at offset 0x30
    bool* mIsIgnoreSame_d{};
    // dynamic_param at offset 0x38
    bool* mIsChangeable_d{};
    // dynamic_param at offset 0x40
    sead::SafeString mASName_d{};
};

}  // namespace uking::action

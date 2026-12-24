#pragma once

#include "Game/Actor/Action/actionAvoidCloseMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AvoidCloseMoveAcc : public AvoidCloseMoveBase {
    SEAD_RTTI_OVERRIDE(AvoidCloseMoveAcc, AvoidCloseMoveBase)
public:
    explicit AvoidCloseMoveAcc(const InitArg& arg);
    ~AvoidCloseMoveAcc() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x98
    const float* mAccRatio_s{};
};

}  // namespace uking::action

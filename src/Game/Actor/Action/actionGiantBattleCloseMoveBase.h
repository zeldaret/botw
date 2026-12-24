#pragma once

#include "Game/Actor/Action/actionBattleCloseMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GiantBattleCloseMoveBase : public BattleCloseMoveBase {
    SEAD_RTTI_OVERRIDE(GiantBattleCloseMoveBase, BattleCloseMoveBase)
public:
    explicit GiantBattleCloseMoveBase(const InitArg& arg);
    ~GiantBattleCloseMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0xa8
    const float* mVibrationPower_s{};
};

}  // namespace uking::action

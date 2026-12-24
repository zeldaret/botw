#pragma once

#include "Game/Actor/Action/actionOneHandAttackWithLegTurn.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GiantOneHandAttackWithLegTurn : public OneHandAttackWithLegTurn {
    SEAD_RTTI_OVERRIDE(GiantOneHandAttackWithLegTurn, OneHandAttackWithLegTurn)
public:
    explicit GiantOneHandAttackWithLegTurn(const InitArg& arg);
    ~GiantOneHandAttackWithLegTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

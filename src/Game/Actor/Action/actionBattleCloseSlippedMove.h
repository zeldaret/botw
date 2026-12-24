#pragma once

#include "Game/Actor/Action/actionAvoidCloseMoveAcc.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseSlippedMove : public AvoidCloseMoveAcc {
    SEAD_RTTI_OVERRIDE(BattleCloseSlippedMove, AvoidCloseMoveAcc)
public:
    explicit BattleCloseSlippedMove(const InitArg& arg);
    ~BattleCloseSlippedMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

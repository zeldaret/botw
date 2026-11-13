#pragma once

#include "Game/Actor/Action/actionBattleCloseMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseMove : public BattleCloseMoveBase {
    SEAD_RTTI_OVERRIDE(BattleCloseMove, BattleCloseMoveBase)
public:
    explicit BattleCloseMove(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
};

}  // namespace uking::action

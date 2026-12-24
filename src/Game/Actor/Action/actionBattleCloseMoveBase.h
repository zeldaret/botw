#pragma once

#include "Game/Actor/Action/actionAvoidCloseMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseMoveBase : public AvoidCloseMove {
    SEAD_RTTI_OVERRIDE(BattleCloseMoveBase, AvoidCloseMove)
public:
    explicit BattleCloseMoveBase(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

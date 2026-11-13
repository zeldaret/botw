#pragma once

#include "Game/Actor/Action/actionBattleCloseMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseGuardRun : public BattleCloseMoveBase {
    SEAD_RTTI_OVERRIDE(BattleCloseGuardRun, BattleCloseMoveBase)
public:
    explicit BattleCloseGuardRun(const InitArg& arg);
    ~BattleCloseGuardRun() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
};

}  // namespace uking::action

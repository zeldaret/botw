#pragma once

#include "Game/Actor/Action/actionBattleCloseMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseGuardWalk : public BattleCloseMoveBase {
    SEAD_RTTI_OVERRIDE(BattleCloseGuardWalk, BattleCloseMoveBase)
public:
    explicit BattleCloseGuardWalk(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

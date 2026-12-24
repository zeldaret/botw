#pragma once

#include "Game/Actor/Action/actionBattleCloseMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BattleCloseWalk : public BattleCloseMoveBase {
    SEAD_RTTI_OVERRIDE(BattleCloseWalk, BattleCloseMoveBase)
public:
    explicit BattleCloseWalk(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

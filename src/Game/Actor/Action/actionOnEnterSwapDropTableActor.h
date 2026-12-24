#pragma once

#include "Game/Actor/Action/actionOnEnterSwapActorFromDropTable.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class OnEnterSwapDropTableActor : public OnEnterSwapActorFromDropTable {
    SEAD_RTTI_OVERRIDE(OnEnterSwapDropTableActor, OnEnterSwapActorFromDropTable)
public:
    explicit OnEnterSwapDropTableActor(const InitArg& arg);
    ~OnEnterSwapDropTableActor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x88
    const int* mDieType_s{};
};

}  // namespace uking::action

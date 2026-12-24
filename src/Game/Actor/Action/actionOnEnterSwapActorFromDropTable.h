#pragma once

#include "Game/Actor/Action/actionOnEnterSwapActorBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class OnEnterSwapActorFromDropTable : public OnEnterSwapActorBase {
    SEAD_RTTI_OVERRIDE(OnEnterSwapActorFromDropTable, OnEnterSwapActorBase)
public:
    explicit OnEnterSwapActorFromDropTable(const InitArg& arg);
    ~OnEnterSwapActorFromDropTable() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x78
    sead::SafeString mTableName_s{};
};

}  // namespace uking::action

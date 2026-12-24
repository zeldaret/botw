#pragma once

#include "Game/Actor/Action/actionAvoidCloseMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AvoidCloseMove : public AvoidCloseMoveBase {
    SEAD_RTTI_OVERRIDE(AvoidCloseMove, AvoidCloseMoveBase)
public:
    explicit AvoidCloseMove(const InitArg& arg);
    ~AvoidCloseMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

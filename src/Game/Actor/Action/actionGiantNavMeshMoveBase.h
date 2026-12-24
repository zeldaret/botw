#pragma once

#include "Game/Actor/Action/actionNavMeshMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GiantNavMeshMoveBase : public NavMeshMoveBase {
    SEAD_RTTI_OVERRIDE(GiantNavMeshMoveBase, NavMeshMoveBase)
public:
    explicit GiantNavMeshMoveBase(const InitArg& arg);
    ~GiantNavMeshMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0xa8
    const float* mVibrationPower_s{};
};

}  // namespace uking::action

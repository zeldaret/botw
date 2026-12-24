#pragma once

#include "Game/Actor/Action/actionStopBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class StopWeaponAttackBase : public StopBase {
    SEAD_RTTI_OVERRIDE(StopWeaponAttackBase, StopBase)
public:
    explicit StopWeaponAttackBase(const InitArg& arg);
    ~StopWeaponAttackBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

#pragma once

#include "Game/Actor/Action/actionTimeredASPlay.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EquipWeaponUse : public TimeredASPlay {
    SEAD_RTTI_OVERRIDE(EquipWeaponUse, TimeredASPlay)
public:
    explicit EquipWeaponUse(const InitArg& arg);
    ~EquipWeaponUse() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x60
    const int* mWeaponIdx_s{};
    // static_param at offset 0x68
    const int* mSignalOnTime_s{};
};

}  // namespace uking::action

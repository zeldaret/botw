#pragma once

#include "Game/Actor/Action/actionAirOctaMove.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AirOctaFloat : public AirOctaMove {
    SEAD_RTTI_OVERRIDE(AirOctaFloat, AirOctaMove)
public:
    explicit AirOctaFloat(const InitArg& arg);
    ~AirOctaFloat() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

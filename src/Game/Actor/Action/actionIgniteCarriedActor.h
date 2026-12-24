#pragma once

#include "Game/Actor/Action/actionOnetimeStopASPlay.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class IgniteCarriedActor : public OnetimeStopASPlay {
    SEAD_RTTI_OVERRIDE(IgniteCarriedActor, OnetimeStopASPlay)
public:
    explicit IgniteCarriedActor(const InitArg& arg);
    ~IgniteCarriedActor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

#pragma once

#include "Game/Actor/Action/actionOnetimeStopBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class Disappear : public OnetimeStopBase {
    SEAD_RTTI_OVERRIDE(Disappear, OnetimeStopBase)
public:
    explicit Disappear(const InitArg& arg);
    ~Disappear() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

#pragma once

#include "Game/Actor/Action/actionRegistedActorUnitAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class RegistedActorBroadCastMessage : public RegistedActorUnitAction {
    SEAD_RTTI_OVERRIDE(RegistedActorBroadCastMessage, RegistedActorUnitAction)
public:
    explicit RegistedActorBroadCastMessage(const InitArg& arg);
    ~RegistedActorBroadCastMessage() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

#pragma once

#include "Game/Actor/Action/actionEventNullASPlay.h"
#include "Game/Actor/actTemporaryCharacterStateChanger.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EventHoverNullASPlay : public EventNullASPlay {
    SEAD_RTTI_OVERRIDE(EventHoverNullASPlay, EventNullASPlay)
public:
    explicit EventHoverNullASPlay(const InitArg& arg);
    ~EventHoverNullASPlay() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void resetAllMotion(ksys::act::Actor* actor) {
        mCharacterStateChanger.resetRigidBodyMotion(actor);
        mCharacterStateChanger.resetCharacterState(actor->getCharacterController());
    }

    act::TemporaryCharacterStateChanger mCharacterStateChanger;
};

}  // namespace uking::action

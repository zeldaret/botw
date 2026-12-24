#pragma once

#include "Game/Actor/Action/actionCreateDrop.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class KokkoCreateDrop : public CreateDrop {
    SEAD_RTTI_OVERRIDE(KokkoCreateDrop, CreateDrop)
public:
    explicit KokkoCreateDrop(const InitArg& arg);
    ~KokkoCreateDrop() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

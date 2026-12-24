#pragma once

#include "Game/Actor/Action/actionDisappear.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ChuchuDissappearEscape : public Disappear {
    SEAD_RTTI_OVERRIDE(ChuchuDissappearEscape, Disappear)
public:
    explicit ChuchuDissappearEscape(const InitArg& arg);
    ~ChuchuDissappearEscape() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

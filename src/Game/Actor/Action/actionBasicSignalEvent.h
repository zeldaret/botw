#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BasicSignalEvent : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BasicSignalEvent, ksys::act::ai::Action)
public:
    explicit BasicSignalEvent(const InitArg& arg);
    ~BasicSignalEvent() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action

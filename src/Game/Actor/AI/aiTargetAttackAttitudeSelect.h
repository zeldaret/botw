#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetAttackAttitudeSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetAttackAttitudeSelect, ksys::act::ai::Ai)
public:
    explicit TargetAttackAttitudeSelect(const InitArg& arg);
    ~TargetAttackAttitudeSelect() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
};

}  // namespace uking::ai

#pragma once

#include "Game/Actor/AI/aiSimpleBeam.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GuardianMiniBeam : public SimpleBeam {
    SEAD_RTTI_OVERRIDE(GuardianMiniBeam, SimpleBeam)
public:
    explicit GuardianMiniBeam(const InitArg& arg);
    ~GuardianMiniBeam() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
};

}  // namespace uking::ai

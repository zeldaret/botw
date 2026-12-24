#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ConnectableRailRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ConnectableRailRoot, ksys::act::ai::Ai)
public:
    explicit ConnectableRailRoot(const InitArg& arg);
    ~ConnectableRailRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
};

}  // namespace uking::ai

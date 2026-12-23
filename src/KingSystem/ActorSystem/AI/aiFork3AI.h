#pragma once

#include "KingSystem/ActorSystem/AI/aiForkAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::act::ai {

class Fork3AI : public ForkAI {
    SEAD_RTTI_OVERRIDE(Fork3AI, ForkAI)
public:
    explicit Fork3AI(const InitArg& arg);
    ~Fork3AI() override;

protected:
};

}  // namespace ksys::act::ai

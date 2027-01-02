#pragma once

#include "Game/Actor/Camera/AI/aiCameraAI.h"
#include "KingSystem/ActorSystem/actAi.h"

namespace uking::ai {

class CameraTool : public CameraAI {
    SEAD_RTTI_OVERRIDE(CameraTool, CameraAI)
public:
    explicit CameraTool(const InitArg& arg);
    ~CameraTool() override;

protected:
};

}  // namespace uking::ai

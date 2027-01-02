#pragma once

#include "Game/Actor/Camera/AI/aiCameraAI.h"
#include "KingSystem/ActorSystem/actAi.h"

namespace uking::ai {

class CameraGameRoot : public CameraAI {
    SEAD_RTTI_OVERRIDE(CameraGameRoot, CameraAI)
public:
    explicit CameraGameRoot(const InitArg& arg);

protected:
};

}  // namespace uking::ai

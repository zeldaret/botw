#pragma once

#include "Game/Actor/Camera/Action/actionCameraTarget.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraLockOn : public CameraTarget {
    SEAD_RTTI_OVERRIDE(CameraLockOn, CameraTarget)
public:
    explicit CameraLockOn(const InitArg& arg);

protected:
};

}  // namespace uking::action

#pragma once

#include "Game/Actor/Camera/Action/actionCameraTarget.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraMagneCatch : public CameraTarget {
    SEAD_RTTI_OVERRIDE(CameraMagneCatch, CameraTarget)
public:
    explicit CameraMagneCatch(const InitArg& arg);
    ~CameraMagneCatch() override;

protected:
};

}  // namespace uking::action

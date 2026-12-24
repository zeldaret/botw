#pragma once

#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraTarget : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraTarget, CameraAction)
public:
    explicit CameraTarget(const InitArg& arg);
    ~CameraTarget() override;

protected:
};

}  // namespace uking::action

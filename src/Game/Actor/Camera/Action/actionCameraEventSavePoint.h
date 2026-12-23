#pragma once

#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAction.h"

namespace uking::action {

class CameraEventSavePoint : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraEventSavePoint, CameraAction)
public:
    explicit CameraEventSavePoint(const InitArg& arg);

protected:
};

}  // namespace uking::action

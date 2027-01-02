#pragma once

#include "Game/Actor/Action/actionGrab.h"
#include "KingSystem/ActorSystem/actAction.h"

namespace uking::action {

class GrabLeft : public Grab {
    SEAD_RTTI_OVERRIDE(GrabLeft, Grab)
public:
    explicit GrabLeft(const InitArg& arg);

protected:
};

}  // namespace uking::action

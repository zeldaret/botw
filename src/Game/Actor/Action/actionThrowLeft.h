#pragma once

#include "Game/Actor/Action/actionThrow.h"
#include "KingSystem/ActorSystem/actAction.h"

namespace uking::action {

class ThrowLeft : public Throw {
    SEAD_RTTI_OVERRIDE(ThrowLeft, Throw)
public:
    explicit ThrowLeft(const InitArg& arg);

protected:
};

}  // namespace uking::action

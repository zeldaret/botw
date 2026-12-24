#pragma once

#include "Game/Actor/Action/actionBindPlayerNodeBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BindPlayerNodeOpen : public BindPlayerNodeBase {
    SEAD_RTTI_OVERRIDE(BindPlayerNodeOpen, BindPlayerNodeBase)
public:
    explicit BindPlayerNodeOpen(const InitArg& arg);

protected:
};

}  // namespace uking::action

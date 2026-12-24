#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Game/Area/Action/actionChemicalObserveBase.h"

namespace uking::action {

class AreaFireObserve : public ksys::game::ChemicalObserveBase {
    SEAD_RTTI_OVERRIDE(AreaFireObserve, ksys::game::ChemicalObserveBase)
public:
    explicit AreaFireObserve(const InitArg& arg);

protected:
};

}  // namespace uking::action

#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::game {

class ChemicalObserveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ChemicalObserveBase, ksys::act::ai::Action)
public:
    explicit ChemicalObserveBase(const InitArg& arg);
    ~ChemicalObserveBase() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
    void calc_() override;
};

}  // namespace ksys::game

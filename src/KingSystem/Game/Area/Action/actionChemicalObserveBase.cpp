#include "KingSystem/Game/Area/Action/actionChemicalObserveBase.h"

namespace ksys::game {

ChemicalObserveBase::ChemicalObserveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChemicalObserveBase::~ChemicalObserveBase() = default;

void ChemicalObserveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void ChemicalObserveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace ksys::game

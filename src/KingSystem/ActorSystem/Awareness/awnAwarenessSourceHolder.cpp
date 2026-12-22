
#include "KingSystem/ActorSystem/Awareness/awnAwarenessSourceHolder.h"

namespace ksys::awn {

AwarenessSourceHolderBase::~AwarenessSourceHolderBase() = default;

bool AwarenessSourceHolder::init() {
    return true;
}

void AwarenessSourceHolder::resetSourceForCalc(u64 par) {
    getSource()->resetForCalcMaybe(par);
}

void AwarenessSourceHolder::calcTerrorsAndEmitSource(u64 par) {
    AwarenessSourceHolderBase::calcTerrorsAndEmitSource(par);
}

void AwarenessSourceHolder::postCalcMaybe() {}

AwarenessSource* AwarenessSourceHolder::getSource() {
    return &mSource;
}

// NON_MATCHING: Needs AITerror
void AwarenessSourceHolderBase::calcTerrorsAndEmitSource(u64 par) {
    // for (auto list = mList_8; list; list = list + 0xa0) {
    // }
    getSource()->emitToAwareness(par);
}

}  // namespace ksys::awn

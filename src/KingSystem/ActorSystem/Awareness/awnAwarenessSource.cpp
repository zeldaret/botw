
#include "KingSystem/ActorSystem/Awareness/awnAwarenessSource.h"

namespace ksys::awn {

AwarenessSource::AwarenessSource() {}

AwarenessSource::~AwarenessSource() {
    mBaseProcLink.reset();
}

void AwarenessSourceBase::resetForCalcMaybe(u64 par) {}

void AwarenessSourceBase::emitToAwareness(u64 par) {}

float AwarenessSourceBase::getRadius() {
    return -1;
}

float AwarenessSource::getRadius() {
    return -1;
}
void AwarenessSource::nullsub() {}

}  // namespace ksys::awn

#include "Game/Actor/AI/aiAncientNecklaceBall.h"

namespace uking::ai {

AncientNecklaceBall::AncientNecklaceBall(const InitArg& arg) : PlayASLiftable(arg) {}

AncientNecklaceBall::~AncientNecklaceBall() = default;

bool AncientNecklaceBall::init_(sead::Heap* heap) {
    return PlayASLiftable::init_(heap);
}

void AncientNecklaceBall::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASLiftable::enter_(params);
}

void AncientNecklaceBall::leave_() {
    PlayASLiftable::leave_();
}

void AncientNecklaceBall::loadParams_() {
    PlayASLiftable::loadParams_();
    getStaticParam(&mLandNoiseLevel_s, "LandNoiseLevel");
    getMapUnitParam(&mGrabNodeIndex_m, "GrabNodeIndex");
    getMapUnitParam(&mGiantNecklaceActiveSaveFlag_m, "GiantNecklaceActiveSaveFlag");
}

}  // namespace uking::ai

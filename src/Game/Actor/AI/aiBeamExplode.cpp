#include "Game/Actor/AI/aiBeamExplode.h"

namespace uking::ai {

BeamExplode::BeamExplode(const InitArg& arg) : SimpleBeam(arg) {}

BeamExplode::~BeamExplode() = default;

bool BeamExplode::init_(sead::Heap* heap) {
    return SimpleBeam::init_(heap);
}

void BeamExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleBeam::enter_(params);
}

void BeamExplode::leave_() {
    SimpleBeam::leave_();
}

void BeamExplode::loadParams_() {
    SimpleBeam::loadParams_();
}

}  // namespace uking::ai

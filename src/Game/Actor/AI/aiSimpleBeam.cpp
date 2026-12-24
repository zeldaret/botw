#include "Game/Actor/AI/aiSimpleBeam.h"

namespace uking::ai {

SimpleBeam::SimpleBeam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SimpleBeam::~SimpleBeam() = default;

bool SimpleBeam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SimpleBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void SimpleBeam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SimpleBeam::loadParams_() {
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mIsDelete_s, "IsDelete");
}

}  // namespace uking::ai

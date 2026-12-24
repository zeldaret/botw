#include "Game/Actor/AI/aiGuardianMiniBeam.h"

namespace uking::ai {

GuardianMiniBeam::GuardianMiniBeam(const InitArg& arg) : SimpleBeam(arg) {}

GuardianMiniBeam::~GuardianMiniBeam() = default;

void GuardianMiniBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleBeam::enter_(params);
}

void GuardianMiniBeam::leave_() {
    SimpleBeam::leave_();
}

void GuardianMiniBeam::loadParams_() {
    SimpleBeam::loadParams_();
}

}  // namespace uking::ai

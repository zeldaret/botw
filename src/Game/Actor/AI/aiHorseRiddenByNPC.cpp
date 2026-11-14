#include "Game/Actor/AI/aiHorseRiddenByNPC.h"

namespace uking::ai {

HorseRiddenByNPC::HorseRiddenByNPC(const InitArg& arg) : DefNormalAI(arg) {}

HorseRiddenByNPC::~HorseRiddenByNPC() = default;

bool HorseRiddenByNPC::init_(sead::Heap* heap) {
    return DefNormalAI::init_(heap);
}

void HorseRiddenByNPC::enter_(ksys::act::ai::InlineParamPack* params) {
    DefNormalAI::enter_(params);
}

void HorseRiddenByNPC::leave_() {
    DefNormalAI::leave_();
}

void HorseRiddenByNPC::loadParams_() {
    DefNormalAI::loadParams_();
    getStaticParam(&mNavMeshCharacterScaleAtPrecise_s, "NavMeshCharacterScaleAtPrecise");
}

}  // namespace uking::ai

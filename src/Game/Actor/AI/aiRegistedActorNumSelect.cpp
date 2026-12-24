#include "Game/Actor/AI/aiRegistedActorNumSelect.h"

namespace uking::ai {

RegistedActorNumSelect::RegistedActorNumSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RegistedActorNumSelect::~RegistedActorNumSelect() = default;

bool RegistedActorNumSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RegistedActorNumSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void RegistedActorNumSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RegistedActorNumSelect::loadParams_() {
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

}  // namespace uking::ai

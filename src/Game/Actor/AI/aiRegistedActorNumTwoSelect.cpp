#include "Game/Actor/AI/aiRegistedActorNumTwoSelect.h"

namespace uking::ai {

RegistedActorNumTwoSelect::RegistedActorNumTwoSelect(const InitArg& arg)
    : RegistedActorNumSelect(arg) {}

RegistedActorNumTwoSelect::~RegistedActorNumTwoSelect() = default;

bool RegistedActorNumTwoSelect::init_(sead::Heap* heap) {
    return RegistedActorNumSelect::init_(heap);
}

void RegistedActorNumTwoSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    RegistedActorNumSelect::enter_(params);
}

void RegistedActorNumTwoSelect::leave_() {
    RegistedActorNumSelect::leave_();
}

void RegistedActorNumTwoSelect::loadParams_() {
    RegistedActorNumSelect::loadParams_();
    getStaticParam(&mNum_s, "Num");
}

}  // namespace uking::ai

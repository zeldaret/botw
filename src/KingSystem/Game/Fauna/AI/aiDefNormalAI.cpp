#include "KingSystem/Game/Fauna/AI/aiDefNormalAI.h"

namespace ksys::game {

DefNormalAI::DefNormalAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool DefNormalAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DefNormalAI::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void DefNormalAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DefNormalAI::loadParams_() {
    getStaticParam(&mIsEscapeFromSameActorType_s, "IsEscapeFromSameActorType");
}

}  // namespace ksys::game

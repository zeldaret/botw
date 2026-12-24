#include "Game/Actor/AI/aiSeqTwoLineReachableAction.h"

namespace uking::ai {

SeqTwoLineReachableAction::SeqTwoLineReachableAction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SeqTwoLineReachableAction::~SeqTwoLineReachableAction() = default;

bool SeqTwoLineReachableAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SeqTwoLineReachableAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void SeqTwoLineReachableAction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SeqTwoLineReachableAction::loadParams_() {
    getStaticParam(&mReachableCheckType1_s, "ReachableCheckType1");
    getStaticParam(&mReachableCheckType2_s, "ReachableCheckType2");
}

}  // namespace uking::ai

#include "Game/Actor/AI/aiPlayASLiftable.h"

namespace uking::ai {

PlayASLiftable::PlayASLiftable(const InitArg& arg) : SimpleLiftable(arg) {}

PlayASLiftable::~PlayASLiftable() = default;

bool PlayASLiftable::init_(sead::Heap* heap) {
    return SimpleLiftable::init_(heap);
}

void PlayASLiftable::enter_(ksys::act::ai::InlineParamPack* params) {
    SimpleLiftable::enter_(params);
}

void PlayASLiftable::leave_() {
    SimpleLiftable::leave_();
}

void PlayASLiftable::loadParams_() {
    getStaticParam(&mIsIgnoreSameOnAS_s, "IsIgnoreSameOnAS");
    getStaticParam(&mIsIgnoreSameOffAS_s, "IsIgnoreSameOffAS");
    getStaticParam(&mOnAS_s, "OnAS");
    getStaticParam(&mOffAS_s, "OffAS");
}

}  // namespace uking::ai

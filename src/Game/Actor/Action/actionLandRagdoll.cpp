#include "Game/Actor/Action/actionLandRagdoll.h"

namespace uking::action {

LandRagdoll::LandRagdoll(const InitArg& arg) : RagdollWithAS(arg) {}

LandRagdoll::~LandRagdoll() = default;

bool LandRagdoll::init_(sead::Heap* heap) {
    return RagdollWithAS::init_(heap);
}

void LandRagdoll::enter_(ksys::act::ai::InlineParamPack* params) {
    RagdollWithAS::enter_(params);
}

void LandRagdoll::leave_() {
    RagdollWithAS::leave_();
}

void LandRagdoll::loadParams_() {
    RagdollWithAS::loadParams_();
}

void LandRagdoll::calc_() {
    RagdollWithAS::calc_();
}

}  // namespace uking::action

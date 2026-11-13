#include "Game/Actor/Action/actionSilentKilled.h"

namespace uking::action {

SilentKilled::SilentKilled(const InitArg& arg) : RagdollWithAS(arg) {}

SilentKilled::~SilentKilled() = default;

bool SilentKilled::init_(sead::Heap* heap) {
    return RagdollWithAS::init_(heap);
}

void SilentKilled::enter_(ksys::act::ai::InlineParamPack* params) {
    RagdollWithAS::enter_(params);
}

void SilentKilled::leave_() {
    RagdollWithAS::leave_();
}

void SilentKilled::loadParams_() {
    RagdollWithAS::loadParams_();
}

void SilentKilled::calc_() {
    RagdollWithAS::calc_();
}

}  // namespace uking::action

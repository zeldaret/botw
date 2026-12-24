#include "Game/Actor/Action/actionOctarockReloadWig.h"

namespace uking::action {

OctarockReloadWig::OctarockReloadWig(const InitArg& arg) : IgniteCarriedActor(arg) {}

OctarockReloadWig::~OctarockReloadWig() = default;

bool OctarockReloadWig::init_(sead::Heap* heap) {
    return IgniteCarriedActor::init_(heap);
}

void OctarockReloadWig::enter_(ksys::act::ai::InlineParamPack* params) {
    IgniteCarriedActor::enter_(params);
}

void OctarockReloadWig::leave_() {
    IgniteCarriedActor::leave_();
}

void OctarockReloadWig::loadParams_() {
    IgniteCarriedActor::loadParams_();
    // FIXME: CALL _ZN4sead14SafeStringBaseIcEaSERKS1_ @ 0x7100b0caa0
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

void OctarockReloadWig::calc_() {
    IgniteCarriedActor::calc_();
}

}  // namespace uking::action

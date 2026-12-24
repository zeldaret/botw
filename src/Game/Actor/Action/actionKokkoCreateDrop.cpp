#include "Game/Actor/Action/actionKokkoCreateDrop.h"

namespace uking::action {

KokkoCreateDrop::KokkoCreateDrop(const InitArg& arg) : CreateDrop(arg) {}

KokkoCreateDrop::~KokkoCreateDrop() = default;

bool KokkoCreateDrop::init_(sead::Heap* heap) {
    return CreateDrop::init_(heap);
}

void KokkoCreateDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    CreateDrop::enter_(params);
}

void KokkoCreateDrop::leave_() {
    CreateDrop::leave_();
}

void KokkoCreateDrop::loadParams_() {
    CreateDrop::loadParams_();
}

void KokkoCreateDrop::calc_() {
    CreateDrop::calc_();
}

}  // namespace uking::action

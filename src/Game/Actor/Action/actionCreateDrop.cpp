#include "Game/Actor/Action/actionCreateDrop.h"

namespace uking::action {

CreateDrop::CreateDrop(const InitArg& arg) : ksys::act::ai::Action(arg) {}

CreateDrop::~CreateDrop() = default;

bool CreateDrop::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void CreateDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void CreateDrop::leave_() {
    ksys::act::ai::Action::leave_();
}

void CreateDrop::loadParams_() {}

void CreateDrop::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

#include "Game/Actor/Action/actionDemoApplyDamage.h"

namespace uking::action {

DemoApplyDamage::DemoApplyDamage(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoApplyDamage::~DemoApplyDamage() = default;

bool DemoApplyDamage::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DemoApplyDamage::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
}

}  // namespace uking::action

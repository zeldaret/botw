#include "Game/Actor/Action/actionDemoApplyDamageForPlayer.h"

namespace uking::action {

DemoApplyDamageForPlayer::DemoApplyDamageForPlayer(const InitArg& arg) : DemoApplyDamage(arg) {}

DemoApplyDamageForPlayer::~DemoApplyDamageForPlayer() = default;

bool DemoApplyDamageForPlayer::init_(sead::Heap* heap) {
    return DemoApplyDamage::init_(heap);
}

void DemoApplyDamageForPlayer::loadParams_() {
    DemoApplyDamage::loadParams_();
}

}  // namespace uking::action

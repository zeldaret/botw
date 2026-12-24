#include "Game/Actor/Action/actionBasicSignalBossAwakeSleep.h"

namespace uking::action {

BasicSignalBossAwakeSleep::BasicSignalBossAwakeSleep(const InitArg& arg) : BasicSignalEvent(arg) {}

BasicSignalBossAwakeSleep::~BasicSignalBossAwakeSleep() = default;

bool BasicSignalBossAwakeSleep::init_(sead::Heap* heap) {
    return BasicSignalEvent::init_(heap);
}

void BasicSignalBossAwakeSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    BasicSignalEvent::enter_(params);
}

void BasicSignalBossAwakeSleep::leave_() {
    BasicSignalEvent::leave_();
}

void BasicSignalBossAwakeSleep::loadParams_() {
    BasicSignalEvent::loadParams_();
}

void BasicSignalBossAwakeSleep::calc_() {
    BasicSignalEvent::calc_();
}

}  // namespace uking::action

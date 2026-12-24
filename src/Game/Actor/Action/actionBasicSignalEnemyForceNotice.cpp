#include "Game/Actor/Action/actionBasicSignalEnemyForceNotice.h"

namespace uking::action {

BasicSignalEnemyForceNotice::BasicSignalEnemyForceNotice(const InitArg& arg)
    : BasicSignalEvent(arg) {}

BasicSignalEnemyForceNotice::~BasicSignalEnemyForceNotice() = default;

bool BasicSignalEnemyForceNotice::init_(sead::Heap* heap) {
    return BasicSignalEvent::init_(heap);
}

void BasicSignalEnemyForceNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    BasicSignalEvent::enter_(params);
}

void BasicSignalEnemyForceNotice::leave_() {
    BasicSignalEvent::leave_();
}

void BasicSignalEnemyForceNotice::loadParams_() {
    BasicSignalEvent::loadParams_();
    getStaticParam(&mInterval_s, "Interval");
}

void BasicSignalEnemyForceNotice::calc_() {
    BasicSignalEvent::calc_();
}

}  // namespace uking::action

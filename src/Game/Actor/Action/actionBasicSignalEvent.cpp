#include "Game/Actor/Action/actionBasicSignalEvent.h"

namespace uking::action {

BasicSignalEvent::BasicSignalEvent(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BasicSignalEvent::~BasicSignalEvent() = default;

bool BasicSignalEvent::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BasicSignalEvent::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void BasicSignalEvent::leave_() {
    ksys::act::ai::Action::leave_();
}

void BasicSignalEvent::loadParams_() {}

void BasicSignalEvent::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action

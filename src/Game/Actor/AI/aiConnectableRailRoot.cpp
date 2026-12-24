#include "Game/Actor/AI/aiConnectableRailRoot.h"

namespace uking::ai {

ConnectableRailRoot::ConnectableRailRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ConnectableRailRoot::~ConnectableRailRoot() = default;

bool ConnectableRailRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ConnectableRailRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void ConnectableRailRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ConnectableRailRoot::loadParams_() {}

}  // namespace uking::ai

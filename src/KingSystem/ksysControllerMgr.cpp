
#include "KingSystem/ksysControllerMgr.h"

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(ControllerMgr)

ControllerInputState* ControllerMgr::getInputState() {
    return &mInputState_38;
}

ControllerMgr::ControllerMgr() = default;
ControllerMgr::~ControllerMgr() {
    mList_b0.clear();
    if (_28) {
        _28->~ControllerMember28();
    }
    _28 = 0;
}

ControllerInputState::Flag ControllerMgr::getModeMaybe() {
    return mInputState_38._1c;
}

void ControllerMgr::postCalc() {}

void ControllerMgr::draw() {}

void* ControllerMgr::null0() {
    return 0;
}
bool ControllerMgr::isInputBitSet(u64 bit) {
    return mInputMask_90.isInputBitSet(bit);
}

void ControllerMgr::setInputBit(u64 bit, bool enabled) {
    mInputMask_90.setInputBit(bit, enabled);
}

[[gnu::noinline]] bool ControllerMgr::isInputFlag80Set() {
    return mInputState_38.isFlag80Set();
}

}  // namespace ksys

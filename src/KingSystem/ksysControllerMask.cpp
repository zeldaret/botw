
#include "KingSystem/ksysControllerMask.h"

namespace ksys::frm {

ControllerInputMask::ControllerInputMask() = default;
ControllerInputMask::~ControllerInputMask() = default;

bool ControllerInputMask::isInputBitSet(Flag bit) {
    return _4.isOnBit(bit);
}

void ControllerInputMask::setInputBit(Flag bit, bool enable) {
    int _v = bit;
    _4.changeBit(bit, enable);
}

void ControllerInputMask::null0() {}
}  // namespace ksys::frm

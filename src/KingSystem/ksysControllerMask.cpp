
#include "KingSystem/ksysControllerMask.h"

namespace ksys::frm {

ControllerInputMask::ControllerInputMask() = default;
ControllerInputMask::~ControllerInputMask() = default;

bool ControllerInputMask::isInputBitSet(Flag bit) {
    return mInput.isOnBit(bit);
}

void ControllerInputMask::setInputBit(Flag bit, bool enable) {
    int _b = int(bit);
    _b *= 1;
    mInput.changeBit(bit, enable);
}

void ControllerInputMask::null0() {}
}  // namespace ksys::frm

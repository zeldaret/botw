
#include "KingSystem/ksysControllerInputState.h"
#include "KingSystem/ksysController.h"

namespace ksys {

// Functions reference a memory location
sead::Vector2f _zero = sead::Vector2f::zero;
sead::Vector2f _flt_min{-FLT_MAX, -FLT_MAX};

ControllerInputState::ControllerInputState() {
    mPointerPos_38.set(_flt_min);
    mPointerPos_40.set(_flt_min);
    _48.set(_flt_min);
    _50.set(_flt_min);
}

ControllerInputState::~ControllerInputState() = default;

int ControllerInputState::null_0() {
    return 1;
}
int ControllerInputState::null_1() {
    return 0;
}
int ControllerInputState::null_2() {
    return 0;
}

bool ControllerInputState::isFlag80Set() {
    return mBits_c.isOn(0x80);
}

sead::Vector2f* ControllerInputState::getPointerPos() {
    sead::Vector2f* pos2;

    switch (_24) {
    case 1:
        pos2 = &mPointerPos_38;
        break;
    case 2:
        pos2 = &mPointerPos_40;
        break;
    default:
        pos2 = &_zero;
        break;
    }
    return pos2;
}

void ControllerInputState::orInputBitsFromSeadController(u32* bits) {
    auto mgr = sead::ControllerMgr::instance();
    if (auto* controller = mgr->getControllerByOrderAs<sead::Controller*>(0)) {
        if (controller->isConnected()) {
            *bits |= controller->getHoldMask() & ~0x8000;
        }
    }
}

// NON_MATCHING: THUNK
void updateInputStateFromSeadController() {
    int value = 1;
    auto mgr = sead::ControllerMgr::instance();
    if (auto* controller = mgr->getControllerByOrderAs<sead::Controller*>(0)) {
        if (controller->isConnected()) {
            value = 0;
        }
    }
    return;
}

}  // namespace ksys

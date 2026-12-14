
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

void ControllerInputState::orInputBitsFromSeadController(sead::BitFlag<u32>* bits) {
    auto mgr = sead::ControllerMgr::instance();
    if (auto* controller = mgr->getControllerByOrderAs<sead::Controller*>(0)) {
        if (controller->isConnected()) {
            bits->set(controller->getHoldMask() & ~0x8000);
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

// NON_MATCHING: large blocks mismatched
void ControllerInputState::mergePointerStateFromSeadController(sead::BitFlag<u32>* padHold,
                                                               bool* pointer_on,
                                                               sead::Vector2f* pointer, s32* _1a4,
                                                               s32* _1a0) {
    auto mgr = sead::ControllerMgr::instance();
    if (auto* sc = mgr->getControllerByOrderAs<sead::Controller*>(0)) {
        if (sc->isConnected()) {
            padHold->set(sc->getHoldMask() & 0x8000);
            if (sc->isPointerOn()) {
                *pointer_on = true;
            }

            if (mBits_c.isOff(0x40) && mBits_c.isOn(0x20) && sc->getPointer().y <= 0.0) {
                if (_20 == 2) {
                    return;
                }
                *pointer = _50;
                if (sc->isPointerOn()) {
                    *_1a4 = 2;
                }
                if (!sc->isHold(0x80)) {
                    *_1a0 = 2;
                }
            } else {
                if (_20 == 2) {
                    return;
                }
                *pointer = _48;
                if (sc->isPointerOn()) {
                    *_1a4 = 1;
                }
                if (!sc->isHold(0x80)) {
                    *_1a0 = 1;
                }
            }
        }
    }
}
}  // namespace ksys

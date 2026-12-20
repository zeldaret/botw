

#include "KingSystem/ksysController.h"
#include <container/seadTreeNode.h>
#include <controller/seadControllerAddon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys {

// Functions reference a memory location
sead::Vector2f DAT_7101ec0eb8 = sead::Vector2f::zero;

Controller::Controller(s64 value)
    : sead::Controller(sead::ControllerMgr::instance()), mID_19c(value) {
    _188.set(_188_Flag::Default);
    if (ControllerMgr::instance()) {
        ControllerMgr::instance()->addSeadController(this);
    }
}

inline void Controller::cleanup() {
    if (mTreeNode_1a8.parent()) {
        mTreeNode_1a8.detachSubTree();
    }
    for (auto child = mTreeNode_1a8.child(); child != NULL; child = child->next()) {
        child->detachSubTree();
    }
    if ((_180 || _178) && ControllerMgr::instance()) {
        ControllerMgr::instance()->removeSeadController(this);
    }
}

Controller::~Controller() {
    cleanup();
}

void Controller::dtorControllerMember1D0() {}

void Controller::dtorControllerMember1D8() {}

int Controller::getPointerMode() {
    return _1a4;
}

void Controller::setClearTrigOnFlush(bool enable) {
    _188.change(_188_Flag::Trigger, enable);
}

void Controller::setReleaseWaitMask(u32 mask) {
    mReleaseWaitMask = mask;
}

inline void Controller::updateReleaseMask() {
    mReleaseMask.set(mPadHold);
    if (mReleaseWaitMask.isOn(Clear::LeftStick)) {
        mReleaseMask.set(Clear::LeftStick);
    }
    if (mReleaseWaitMask.isOn(Clear::RightStick)) {
        mReleaseMask.set(Clear::RightStick);
    }
    mReleaseMask = mReleaseMask & mReleaseWaitMask;
    _188.set(_188_Flag::_4);
}

void Controller::applyControllerMaskAndClear() {
    updateReleaseMask();
    clearInput(mReleaseMask);
}

void Controller::clearInput(u32 value) {
    auto seadPadMask = (1 << cPadIdx_Max) - 1;
    if (value & seadPadMask) {
        mPadHold.reset(value);
        mPadTrig.reset(value);
        mPadRelease.reset(value);
        mPadRepeat.reset(value);
        for (s32 i = 0; i < mPadBitMax; i++) {
            if (((value >> i) & 1) != 0) {
                mPadHoldCounts[i] = 0;
            }
        }
        if ((value & (1 << cPadIdx_Touch)) != 0) {
            _1a0 = 0;
        }
    }
    if ((value & Clear::Sticks) != 0) {  // Clear Left / Right Stick
        if (value & Clear::LeftStick) {  // Clear Right Stick
            mLeftStick = sead::Vector2f::zero;
        }
        if ((value & Clear::RightStick) != 0) {  // Clear Left Stick
            mRightStick = sead::Vector2f::zero;
        }
    }

    if ((value & Clear::AnalogTriggers) != 0) {  // Clear Analog Triggers
        mLeftAnalogTrigger = 0.0f;
        mRightAnalogTrigger = 0.0f;
    }
    if ((value & Clear::Pointers) != 0) {
        mPointerS32.x = sead::Vector2f::zero.x;                           // 0x118
        mPointerS32.y = sead::Vector2f::zero.y;                           // 0x118
        mPointer.x = mPointerS32.x;                                       // 0x18
        mPointer.y = mPointerS32.y;                                       // 0x18
        mPointerFlag.reset(cPointerOn | cPointerOnNow | cPointerOffNow);  // 0x14
        _1a4 = 0;                                                         // 0x1a4
    }

    // for (auto it = getWrappers().begin(); it != getWrappers().end(); ++it) {
    for (auto& it : getWrappers()) {
        auto pad = (getHoldMask() & (~getTrigMask())) | getReleaseMask();
        bool pointer = !isPointerOnNow() && mPointerFlag.isOn(cPointerOn | cPointerOffNow);
        it.calc(pad, pointer);
    }
}

void Controller::setForceClearMask(u32 mask) {
    mForceClearMask = mask;
}

void* Controller::getMember1D0() {
    return &_1d0;
}

void Controller::disableInputMerge() {
    _188.reset(0x1);
}

void Controller::disablePointerMerge() {
    _188.reset(0x2);
}

void Controller::addChildController(Controller* other) {
    mTreeNode_1a8.pushBackChild(&other->mTreeNode_1a8);
}

void Controller::setEnabled(bool enable) {
    _188.change(0x10, enable);
}

void Controller::calcImpl_() {
    ControllerInputState* state;
    if (ControllerMgr::instance() && (state = ControllerMgr::instance()->getInputState())) {
        mPadHold = state->mBits_10;
        mLeftStick = state->mLeftStick;
        mRightStick = state->mRightStick;
        mLeftAnalogTrigger = state->mLeftTrigger_14;
        mRightAnalogTrigger = state->mRightTrigger_18;
        _1a4 = state->_24;
        _1a0 = state->_20;
        auto bit1 = state->mBits_c.isOnBit(1);
        if (state->_24) {
            auto pos = state->getPointerPos();
            mPointer = *pos;
        }
        if (_188.isOn(_188_Flag::InputMerge)) {
            state->orInputBitsFromSeadController(&mPadHold);
        }
        if (_188.isOn(_188_Flag::PointerMerge)) {
            state->mergePointerStateFromSeadController(&mPadHold, &bit1, &mPointer, &_1a4, &_1a0);
        }
        mPointerFlag.changeBit(0, bit1);
        calcDevice();
        return;
    }
    clearInput(_18c);
}

void Controller::calc() {
    auto tree = mTreeNode_1a8.parent();
    if (tree && tree->value()->_188.isOff(_188_Flag::Calced)) {
        return;
    }

    if (!isEnabled()) {  // Enabled
        _188.set(_188_Flag::Something);
        clearInput(_18c);
        updateDerivativeParams_(getHoldMask(), isPointerOn());
        _188.set(_188_Flag::Calced);
        return;
    }

    auto holdBits = getHoldMask();         // 0x114
    auto pointerFlagBits = isPointerOn();  // 0x14

    sead::Controller::calcImpl_();

    bool is_release = false;                        // = false;
    if (_188.testAndClear(_188_Flag::Something)) {  // Uninitialized
        updateReleaseMask();
        is_release = true;
    }

    if (_188.isOn(_188_Flag::_4)) {  // Ready?
        const auto releasable = GetControllerState() | Clear::Controls;
        mReleaseMask = mReleaseMask & releasable;
        if (mReleaseWaitMask.isOn(Clear::LeftStick) && mLeftStick.squaredLength() < 0.0001f) {
            mReleaseMask.reset(Clear::LeftStick);
        }
        if (mReleaseWaitMask.isOn(Clear::RightStick) && mRightStick.squaredLength() < 0.0001f) {
            mReleaseMask.reset(Clear::RightStick);
        }
        if (mReleaseMask) {
            clearInput(mReleaseMask);
        } else {
            _188.reset(_188_Flag::_4);
        }
    }
    if (mForceClearMask) {
        clearInput(mForceClearMask);
    }

    updateDerivativeParams_(holdBits, pointerFlagBits);

    if (is_release && _188.isOn(_188_Flag::Trigger)) {
        mPadTrig.makeAllZero();
    }

    bool is_idle = true;
    for (auto it = getAddons().begin(); it != getAddons().end(); ++it) {
        if (it->calc()) {
            is_idle = false;
        }
    }
    if (is_idle && isIdle_()) {
        mIdleFrame++;  // 0x110
    } else {
        mIdleFrame = 0;
    }
    for (auto it = getWrappers().begin(); it != getWrappers().end(); ++it) {
        it->calc(holdBits, pointerFlagBits);
    }

    _188.set(_188_Flag::Calced);
}

// NON_MATCHING: Setting String to Empty?
const sead::SafeString controllerName{};
void Controller::getName() {
    controllerName = sead::SafeString::cEmptyString;
}

void Controller::calcDevice() {}

bool Controller::isEnabled_() {
    return true;
}

bool Controller::isEnabled() {
    if (ControllerMgr::instance() &&
        ControllerMgr::instance()->isControllerInputMaskBitSet(mID_19c)) {
        auto node = mTreeNode_1a8.parent();
        while (node) {
            Controller* c = node->value();

            if (!c->_188.isOn(_188_Flag::Enabled)) {
                break;
            }
            if (!c->isEnabled()) {
                break;
            }
            node = node->parent();
        }
        if (!node) {
            return isEnabled_();
        }
    }
    return false;
}

void Controller::clearCalcedFlag() {
    _188.reset(_188_Flag::Calced);
}

u32 GetControllerState() {
    auto mgr = ControllerMgr::instance();
    if (mgr) {
        auto state = ControllerMgr::instance()->getInputState();
        if (state) {
            return state->mBits_10 & 0xfffff;
        }
    }
    return 0;
}

sead::Vector2f* getControllerPointerPosMaybe() {
    sead::Vector2f* vec;
    if (ControllerMgr::instance()) {
        vec = &DAT_7101ec0eb8;
        if (auto state = ControllerMgr::instance()->getInputState()) {
            return &state->mPointerPos_40;
        }
        return vec;
    }
    return &DAT_7101ec0eb8;
}

ControllerInputState::Flag getControllerInstanceModeMaybe() {
    return ControllerMgr::instance()->getModeMaybe();
}

bool isControllerInputStateFlag80Set() {
    return ControllerMgr::instance()->isInputFlag80Set();
}

}  // namespace ksys

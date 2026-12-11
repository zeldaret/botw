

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

void Controller::applyControllerMaskAndClear() {
    mReleaseMask.set(mPadHold);
    u32 v1 = mReleaseWaitMask;
    u32 v2 = mReleaseMask;
    v2 = v2 | (v1 & 0x10000000) | (v1 & 0x20000000);
    if ((mReleaseWaitMask & 0x30000000) != 0) {
        mReleaseMask = v2;
    }
    mReleaseMask = v2 & v1;
    _188.set(0x4);
    clearInput(mReleaseMask);
}
// NON_MATCHING: Needs access to mWrappers in sead::Controller
//   Register mismatch
void Controller::clearInput(u32 value) {
    if ((value & 0xfffffff) != 0) {
        mPadTrig.reset(value);
        mPadRelease.reset(value);
        mPadHold.reset(value);
        mPadRepeat.reset(value);
        for (s32 i = 0; i < mPadBitMax; i++) {
            if ((value >> i) & 1) {
                mPadHoldCounts[i] = 0;
            }
        }
        if (value & 0x8000) {
            _1a0 = 0;
        }
    }
    if (value & Clear::Sticks) {         // Clear Left / Right Stick
        if (value & Clear::LeftStick) {  // Clear Right Stick
            mLeftStick = sead::Vector2f::zero;
        }
        if (value & Clear::RightStick) {  // Clear Left Stick
            mRightStick = sead::Vector2f::zero;
        }
    }

    if (value & Clear::AnalogTriggers) {  // Clear Analog Triggers
        mLeftAnalogTrigger = 0.0;
        mRightAnalogTrigger = 0.0;
    }
    if (value & Clear::Pointers) {  // Clear Pointers
        mPointerS32 = sead::Vector2i{0, 0};
        mPointer = sead::Vector2f::zero;

        mPointerFlag.reset(0x7);
        _1a4 = 0;
    }
    /*
    for (auto& wrapper : getWrappers()) {
        wrapper.calc((mPadHold & (mPadTrig ^ 0xffffffff)) | mPadRelease,
                     mPointerFlag.isOff(0x2) && mPointerFlag.isOn(0x5));
    }
    */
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

void Controller::updateReleaseMask() {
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

// NON_MATCHING: Grumble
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

    // bool update = false;  // = false;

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

// NON_MATCHING: Unknown ptr address
void Controller::getName() {
    // 7102578000 => PTR_DAT_7102578db0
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

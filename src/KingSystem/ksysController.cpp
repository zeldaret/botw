
#include "KingSystem/ksysController.h"
#include <container/seadTreeNode.h>
#include <controller/seadControllerMgr.h>
#include <controller/seadControllerWrapper.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys {

// Functions reference a memory location
sead::Vector2f DAT_7101ec0eb8 = sead::Vector2f::zero;

SEAD_SINGLETON_DISPOSER_IMPL(ControllerMgr)

Controller::Controller(s64 value)
    : sead::Controller(sead::ControllerMgr::instance()), mID_19c(value) {
    _188.set(0x13);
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
    _188.change(0x80, enable);
}

void Controller::setReleaseWaitMask(u32 mask) {
    _190 = mask;
}

void Controller::applyControllerMaskAndClear() {
    _198.set(mPadHold);
    u32 v1 = _190;
    u32 v2 = _198;
    v2 = v2 | (v1 & 0x10000000) | (v1 & 0x20000000);
    if ((_190 & 0x30000000) != 0) {
        _198 = v2;
    }
    _198 = v2 & v1;
    _188.set(0x4);
    clearInput(_198);
}
// NON_MATCHING: Needs access to mWrappers in sead::Controller
//   possibly exposed using getWrappers
void Controller::clearInput(sead::BitFlag<u32> value) {
    if (value.isOn(0xfffffff)) {
        mPadTrig.reset(value);
        mPadRelease.reset(value);
        mPadHold.reset(value);
        mPadRepeat.reset(value);
        for (s32 i = 0; i < mPadBitMax; i++) {
            if (value.isOnBit(i)) {
                mPadHoldCounts[i] = 0;
            }
        }
        if (value.isOn(0x8000)) {
            _1a0 = 0;
        }
    }
    if (value.isOn(0x30000000)) {
        if (value.isOn(0x10000000)) {
            mLeftStick = sead::Vector2f::zero;
        }
        if (value.isOn(0x20000000)) {
            mRightStick = sead::Vector2f::zero;
        }
    }
    if (value.isOn(0x40000000)) {
        mLeftAnalogTrigger = 0.0;
        mRightAnalogTrigger = 0.0;
    }
    if (value.isOn(0x80000000)) {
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
    _194 = mask;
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

// NON_MATCHING: not implemented yet
void Controller::calc() {}
// NON_MATCHING not implemented yet
void Controller::calcImpl_() {}

// NON_MATCHING: Unknown ptr address
void Controller::getName() {
    // 7102578000 => PTR_DAT_7102578db0
}

void Controller::calcDevice() {}

bool Controller::isEnabled_() {
    return true;
}
// NON_MATCHING: missing block
bool Controller::isEnabled() {
    if (ControllerMgr::instance() &&
        ControllerMgr::instance()->isControllerInputMaskBitSet(mID_19c)) {
        sead::TTreeNode<Controller*>* node = mTreeNode_1a8.parent();
        while (true) {
            if (!node) {
                return isEnabled();
            }
            Controller* parent = node->parent()->value();
            if (parent->_188.isOn(0x10)) {
                break;
            }
            if (!parent->isEnabled()) {
                break;
            }
            node = node->parent();
        }
    }
    return false;
}

void Controller::clearCalcedFlag() {
    _188.reset(0x20);
}

[[gnu::noinline]] ControllerInputState* ControllerMgr::getInputState() {
    return &mInputState_38;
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

ControllerMgr::ControllerMgr() = default;
ControllerMgr::~ControllerMgr() {
    mList_b0.clear();
    if (_28) {
        _28->~ControllerMember28();
    }
    _28 = 0;
}

[[gnu::noinline]] ControllerInputState::Flag ControllerMgr::getModeMaybe() {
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

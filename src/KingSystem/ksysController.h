#pragma once

#include <container/seadTreeNode.h>
#include <controller/seadController.h>
#include <controller/seadControllerMgr.h>
#include <controller/seadControllerWrapper.h>
#include <controller/seadControllerWrapperBase.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

#include <cfloat>

sead::Vector2f flt_min{-FLT_MAX, -FLT_MAX};

#define CLASS_SIZE_TEMPLATE                                                                        \
    template <int s>                                                                               \
    struct ClassSize;

#define CLASS_SIZE_IMPL(x) ClassSize<sizeof(x)> __ClassSize__;

class ControllerInputState {
public:
    ControllerInputState();
    virtual ~ControllerInputState();

    bool _8 = false;  // 9-b padding
    sead::BitFlag<u32> mBits_c;
    sead::BitFlag<u32> mBits_10;
    float mLeftTrigger_14 = 0;
    float mRightTrigger_18 = 0;
    int _1c = 0;
    int _20 = 0;
    int _24 = 0;
    sead::Vector2f mLeftStick = sead::Vector2f::zero;
    sead::Vector2f mRightStick = sead::Vector2f::zero;
    sead::Vector2f mPointerPos_38 = flt_min;
    sead::Vector2f mPointerPos_40 = flt_min;
    sead::Vector2f _48 = flt_min;
    sead::Vector2f _50 = flt_min;

    bool isFlag80Set();
    int null_0();
    int null_1();
    int null_2();
    sead::Vector2f* getPointerPos();
    void orInputBitsFromSeadController(u32* bits);
};
// THUNK
void updateInputStateFromSeadController();

// CLASS_SIZE_TEMPLATE
// CLASS_SIZE_IMPL(ControllerInputState)

KSYS_CHECK_SIZE_NX150(ControllerInputState, 0x58);  // 88

class Controller : public sead::Controller {
    SEAD_RTTI_OVERRIDE(Controller, sead::Controller)

public:
    class ControllerMember1D0 {
    public:
        virtual ~ControllerMember1D0() = default;
    };

    class ControllerMember1D8 {
    public:
        virtual ~ControllerMember1D8() = default;
    };

    Controller(s64 value);
    ~Controller();

    void* _178 = {};
    void* _180 = {};

    sead::BitFlag<u32> _188 = 0;
    sead::BitFlag<u32> _18c = -1;
    sead::BitFlag<u32> _190 = -1;
    sead::BitFlag<u32> _194 = 0;
    sead::BitFlag<u32> _198 = 0;

    int _19c = 0;
    int _1a0 = 0;
    int _1a4 = 0;
    sead::TTreeNode<Controller*> mTreeNode_1a8{this};
    ControllerMember1D0 _1d0{};
    ControllerMember1D8 _1d8{};
    bool _1e0 = false;
    int _1e4 = 0;
    int _1e8 = 0;
    int _1ec;

    bool isEnabled();
    int getPointerMode();
    void setClearTrigOnFlush(bool enable);
    void setReleaseWaitMask(u32 mask);
    void applyControllerMaskAndClear();
    void clearInput(sead::BitFlag<u32> value);
    void setForceClearMask(u32 mask);
    void* getMember1D0();
    void disableInputMerge();
    void disablePointerMerge();
    void addChildController(Controller* other);
    void setEnabled(bool enable);
    void getName();
    void calc() override;
    void calcImpl_() override;
    void calcDevice();
    bool isEnabled_();
    void clearCalcedFlag();

    void cleanup();

    static void dtorControllerMember1D8();
    static void dtorControllerMember1D0();
};
sead::Vector2f* getControllerPointerPosMaybe();

// static_assert(sizeof(sead::Controller) == 0x15c, "sead::Controller size mismatch");
// static_assert(sizeof(sead::ControllerWrapperBase) == 0x174,
//               "sead::ControllerWrapperBase size mismatch");
// CLASS_SIZE_TEMPLATE
// CLASS_SIZE_IMPL(Controller)

KSYS_CHECK_SIZE_NX150(Controller, 0x1f0);  // 496

class ControllerMgr : public sead::ControllerMgr {
    SEAD_SINGLETON_DISPOSER(ControllerMgr)

public:
    ControllerMgr();
    virtual ~ControllerMgr();

    void addSeadController(Controller* controller);
    void removeSeadController(Controller* controller);
    bool isControllerInputMaskBitSet(sead::BitFlag<u32> flag);
    ControllerInputState* getInputState();
};

}  // namespace ksys

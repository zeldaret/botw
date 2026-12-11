#pragma once

#include <container/seadTreeNode.h>
#include <controller/seadController.h>
#include <controller/seadControllerWrapper.h>
#include <controller/seadControllerWrapperBase.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/ksysControllerInputState.h"
#include "KingSystem/ksysControllerMask.h"
#include "KingSystem/ksysControllerMgr.h"

namespace ksys {

#define CLASS_SIZE_TEMPLATE                                                                        \
    template <int s>                                                                               \
    struct ClassSize;

#define CLASS_SIZE_IMPL(x) ClassSize<sizeof(x)> __ClassSize__;

class Controller : public sead::Controller {
    SEAD_RTTI_OVERRIDE(Controller, sead::Controller)

    enum Clear {
        LeftStick = 1 << 28,                            // 0x1000_0000
        RightStick = 1 << 29,                           // 0x2000_0000
        Sticks = LeftStick | RightStick,                // 0x3000_0000
        AnalogTriggers = 1 << 30,                       // 0x4000_0000
        Pointers = 1 << 31,                             // 0x8000_0000
        Controls = Sticks | AnalogTriggers | Pointers,  // 0xf000_0000
    };
    enum _188_Flag {
        InputMerge = 1 << 0,    // 0x1
        PointerMerge = 1 << 1,  // 0x2
        _4 = 1 << 2,            // 0x4 Initialized
        Something = 1 << 3,     // 0x8 calc() Enabled?
        Enabled = 1 << 4,       // 0x10
        Calced = 1 << 5,        // 0x20
        _40 = 1 << 6,           // 0x40
        Trigger = 1 << 7,       // 0x80
        Default = InputMerge | PointerMerge | Enabled,

    };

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
    sead::BitFlag<u32> mReleaseWaitMask = -1;  // clear Flags in calc()
    sead::BitFlag<u32> mForceClearMask = 0;
    sead::BitFlag<u32> mReleaseMask = 0;  // Clear Flags clearInputs()

    int mID_19c = 0;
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
    void clearInput(u32 value);
    void setForceClearMask(u32 mask);
    void* getMember1D0();
    void disableInputMerge();
    void disablePointerMerge();
    void addChildController(Controller* other);
    void setEnabled(bool enable);
    void calc() override;
    void calcImpl_() override;
    virtual void getName();
    virtual void calcDevice();
    virtual bool isEnabled_();
    void clearCalcedFlag();

    void cleanup();

    void updateReleaseMask();  // unimplemented

    static void dtorControllerMember1D8();
    static void dtorControllerMember1D0();
};

u32 GetControllerState();

sead::Vector2f* getControllerPointerPosMaybe();

ControllerInputState::Flag getControllerInstanceModeMaybe();

bool isControllerInputStateFlag80Set();

KSYS_CHECK_SIZE_NX150(Controller, 0x1f0);  // 496

}  // namespace ksys

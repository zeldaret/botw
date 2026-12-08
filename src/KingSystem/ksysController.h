#pragma once

#include <container/seadTreeNode.h>
#include <controller/seadController.h>
#include <controller/seadControllerMgr.h>
#include <controller/seadControllerWrapper.h>
#include <controller/seadControllerWrapperBase.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/ksysControllerInputState.h"
#include "KingSystem/ksysControllerMask.h"

namespace ksys {

#define CLASS_SIZE_TEMPLATE                                                                        \
    template <int s>                                                                               \
    struct ClassSize;

#define CLASS_SIZE_IMPL(x) ClassSize<sizeof(x)> __ClassSize__;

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

ControllerInputState::Flag getControllerInstanceModeMaybe();

bool isControllerInputStateFlag80Set();

KSYS_CHECK_SIZE_NX150(Controller, 0x1f0);  // 496

class ControllerMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ControllerMgr)

public:
    class ControllerMemberA0 {
    public:
        virtual ~ControllerMemberA0() = default;
    };
    class ControllerMember28 {
    public:
        ControllerMember28();
        virtual void firstFunc() {}
        virtual ~ControllerMember28() = default;
    };

    ControllerMgr();
    virtual ~ControllerMgr();

public:
    ControllerMember28* _28 = 0;
    s32 _30 = 0;
    s32 _34;
    ControllerInputState mInputState_38;
    ksys::frm::ControllerInputMask mInputMask_90;
    ControllerMemberA0 _a0{};
    int _a8 = 0;
    int _ac;
    sead::OffsetList<Controller*> mList_b0;
    sead::CriticalSection mCriticalSection_c8;
    void* _108 = 0;
    s32 _110 = 0;
    s32 _114 = 0;
    float _118 = 150.0;
    float _11c = 15.0;
    float _120 = 270.0;
    float _124 = 0.0;
    float _128 = 31.0;
    s32 _12c = 2;
    bool _130 = false;
    bool _131 = false;
    bool _132 = false;
    bool _133 = true;
    u8 _134 = 1;
    bool _135 = true;
    u8 _136;
    u8 _137;
    s32 _138 = 0;
    u8 _13c[4];

    void addSeadController(Controller* controller);
    void removeSeadController(Controller* controller);
    bool isControllerInputMaskBitSet(sead::BitFlag<u32> flag);
    [[gnu::noinline]] ControllerInputState* getInputState();

    ControllerInputState::Flag getModeMaybe();
    void postCalc();
    void draw();
    void* null0();
    void setInputBit(u64 bit, bool enabled);
    bool isInputBitSet(u64 bit);
    [[gnu::noinline]] bool isInputFlag80Set();
};

// CLASS_SIZE_TEMPLATE
// CLASS_SIZE_IMPL(ControllerMgr)  // 320

KSYS_CHECK_SIZE_NX150(ControllerMgr, 0x140);  // 320
}  // namespace ksys

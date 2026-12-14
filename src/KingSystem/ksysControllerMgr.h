#pragma once

#include <controller/seadControllerMgr.h>
#include "KingSystem/ksysController.h"
#include "KingSystem/ksysControllerInputState.h"

namespace ksys {

class Controller;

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
    sead::OffsetList<ksys::Controller*> mList_b0;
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

    void addSeadController(ksys::Controller* controller);
    void removeSeadController(ksys::Controller* controller);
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

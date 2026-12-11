#pragma once

#include <cfloat>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

// inline constexpr sead::Vector2f _flt_min{-FLT_MAX, -FLT_MAX};

class ControllerInputState {
    SEAD_RTTI_BASE(ControllerInputState)
public:
    ControllerInputState();
    virtual ~ControllerInputState();

    SEAD_ENUM(Flag, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13)

    bool _8 = false;  // _9 to _b padding
    sead::BitFlag<u32> mBits_c;
    sead::BitFlag<u32> mBits_10;
    float mLeftTrigger_14 = 0;
    float mRightTrigger_18 = 0;
    Flag _1c = Flag::_0;
    int _20 = 0;
    int _24 = 0;
    sead::Vector2f mLeftStick = sead::Vector2f::zero;
    sead::Vector2f mRightStick = sead::Vector2f::zero;
    sead::Vector2f mPointerPos_38;
    sead::Vector2f mPointerPos_40;
    sead::Vector2f _48;
    sead::Vector2f _50;

    bool isFlag80Set();
    int null_0();
    int null_1();
    int null_2();
    sead::Vector2f* getPointerPos();
    void orInputBitsFromSeadController(sead::BitFlag<u32>* bits);
    void mergePointerStateFromSeadController(sead::BitFlag<u32>* panHold, bool* pointer_on,
                                             sead::Vector2f* pointer, s32* _1a4, s32* _1a0);
};
// THUNK
void updateInputStateFromSeadController();

// CLASS_SIZE_TEMPLATE
// CLASS_SIZE_IMPL(ControllerInputState)

KSYS_CHECK_SIZE_NX150(ControllerInputState, 0x58);  // 88
}  // namespace ksys

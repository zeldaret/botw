#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::frm {

class ControllerInputMask {
public:
    ControllerInputMask();
    virtual ~ControllerInputMask();

    SEAD_ENUM(Flag, _0, _1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13)

    // Bits are likely active controller IDs
    //  See ksys::Controller::ctor(int id) => mControllerID_19c
    sead::BitFlag<u32> mInput = 0;

    bool isInputBitSet(Flag bit);
    void setInputBit(Flag bit, bool enabled);

    void null0();
};

KSYS_CHECK_SIZE_NX150(ControllerInputMask, 0x10);  // 16

}  // namespace ksys::frm

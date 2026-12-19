#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class DropData {  // size 0xa90
public:
    SEAD_RTTI_BASE(DropData)

    DropData() = default;
    virtual ~DropData() = default;

    void deleteDropData();  // calls virtual delete function

    int v = 0;
    sead::FixedSafeString<64> mStr{};
};

}  // namespace uking::act

#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actDamageManagerBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class ForcedDamageEx : public ForcedDamage {
    SEAD_RTTI_OVERRIDE(ForcedDamageEx, ForcedDamage)

public:
    ~ForcedDamageEx() override { ; }

    void reset() override;
    void combine(ksys::act::IForcedDamage* other) override;

    u32 mFlags;
    sead::Vector3f mDirection;
    f32 mDirectionScale;
    bool mHasDirection;
};
KSYS_CHECK_SIZE_NX150(ForcedDamageEx, 0x38);

}  // namespace uking::act

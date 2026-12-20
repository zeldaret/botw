#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class DamageMgr : public DamageManagerBase {
public:
    SEAD_RTTI_OVERRIDE(DamageMgr, DamageManagerBase)
    DamageMgr() = default;
    virtual ~DamageMgr() = default;
    int _68;
    int _6c;
};

}  // namespace uking::act

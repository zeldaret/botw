#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class ActorAtk {
public:
    SEAD_RTTI_BASE(ActorAtk)
    ActorAtk() = default;
    virtual ~ActorAtk() = default;
    static ActorAtk* makeForActor(ksys::act::Actor* actor, sead::Heap* heap);
    // vt0 rtti        0 (0x0)
    // vt1 rtti        8 (0x8)
    // vt2 dtor       16 (0x10)
    // vt3 dtorDelete 24 (0x18)
    virtual void init();                // vt4   32 (0x20)
    virtual void m5();                  // vt5   40 (0x28)
    virtual void free();                // vt6   48 (0x30)
    virtual void m7();                  // vt7   56 (0x38)
    virtual void m8();                  // vt8   64 (0x40)
    virtual void m9();                  // vt9   72 (0x48)
    virtual void m10();                 // vt10  80 (0x50)
    virtual void hasAttackInfoMaybe();  // vt11  88 (0x58)
    virtual void reset();               // vt12  96 (0x60)
    virtual void reset_0();             // vt13 104 (0x68)
};

}  // namespace uking::act

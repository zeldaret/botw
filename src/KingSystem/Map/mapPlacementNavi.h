#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/GameToolBase.h"
#include "KingSystem/Utils/Types.h"

#define CLASS_SIZE_TEMPLATE                                                                        \
    template <int s>                                                                               \
    struct ClassSize;

#define CLASS_SIZE_IMPL(x) ClassSize<sizeof(x)> __ClassSize__;

namespace ksys::map {
class PlacementNavi : public game::GameToolBase {
public:
    PlacementNavi();
    virtual ~PlacementNavi();

    const char* getName() override;
    const char* getJpName() override;
    void m1_null() override;
    s32 calcInput() override;
    void m9_null() override;
    void draw(char* cstr, bool par3) override;  // was drawMapSectionGrid

    // 0x00-0x08 vTable
    // 0x08-0x30 GameToolBase
    u32 _30 = 5;
    sead::Vector3f _34;
    act::Actor* mPtrActor_40;
    ksys::Controller mController_48{0xb};
};

KSYS_CHECK_SIZE_NX150(PlacementNavi, 0x238);  // 568

}  // namespace ksys::map

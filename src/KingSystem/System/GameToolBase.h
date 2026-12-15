#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

// Stubbed Class - Remove this
namespace ksys {
class Controller {
public:
    [[gnu::noinline]] Controller(s64 id);
    [[gnu::noinline]] ~Controller();
    s64 mId;
    sead::FixedSafeString<32> str{};
    u8 _0[0x1f0 - 0x4 - 64];
};
KSYS_CHECK_SIZE_NX150(Controller, 0x1f0);  // 496
}  // namespace ksys

namespace ksys::game {

class GameToolBase {
    SEAD_RTTI_BASE(GameToolBase)

public:
    GameToolBase(ksys::Controller* ptr) { mController_28 = ptr; }
    virtual ~GameToolBase() = default;

    virtual const char* getName() = 0;
    virtual const char* getJpName() = 0;
    virtual void update();
    virtual s32 calcInput();  // m2
    virtual void calcCameraMaybe(long par2, long par3, long par4);
    virtual s32 onActivateMaybe();
    virtual void onDeactivateMaybe();
    virtual void m6_null();
    virtual void m7_null();
    virtual void m8_null();
    virtual void draw();
    virtual void m10_null();
    virtual void m11_null(char* cstr, bool par3);

    void* _8 = 0;
    void* _10 = 0;
    void* _18 = 0;
    void* _20 = 0;
    Controller* mController_28;
};
}  // namespace ksys::game

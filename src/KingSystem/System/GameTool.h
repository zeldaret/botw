#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/System/GameToolBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::game {
class GameTool : public GameToolBase {
    SEAD_SINGLETON_DISPOSER(GameTool)
public:
    GameTool();
    virtual ~GameTool() = default;

    // 0x00-0x08 vTable
    // 0x08-0x30 GameToolBase
    // 0x30-0x50 Disposer
    // 0x50-0x54 Packing of 4 bytes
    int _50_pad;  //
    bool _54;
    bool _55;
    bool _56;
    bool _57;
    ksys::Controller _58{0xc};
    u64 _248;
    int _250;
    bool _254;
    bool _255;
    bool _256;
    bool _257;
    bool _258;
    bool _259;
    bool _25a;
    bool _25b;
    s32 _25c;
};

KSYS_CHECK_SIZE_NX150(GameTool, 0x260);  // 608
}  // namespace ksys::game

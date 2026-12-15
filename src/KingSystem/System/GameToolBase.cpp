
#include "KingSystem/System/GameToolBase.h"

namespace ksys {
Controller::Controller(s64 id) {
    mId = id;
}
[[gnu::noinline]] Controller::~Controller() {};
}  // namespace ksys

namespace ksys::game {

void GameToolBase::m1_null() {}

s32 GameToolBase::calcInput() {  // m2
    return 0;
}

void GameToolBase::m_3(long par2, long par3, long par4) {
    // copyLookAtCameraNormalizeUp(par2, par4);
    // copyLookAtCameraNormalizeUp(par3, par4);
}

s32 GameToolBase::m4_return1() {
    return 1;
}

void GameToolBase::m5_null() {}

void GameToolBase::m6_null() {}

void GameToolBase::m7_null() {}

void GameToolBase::m8_null() {}

void GameToolBase::m9_null() {}

void GameToolBase::m10_null() {}

void GameToolBase::draw(char* cstr, bool par2) {}

}  // namespace ksys::game

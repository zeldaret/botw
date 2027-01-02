
#include "KingSystem/System/GameToolBase.h"

namespace ksys {
Controller::Controller(s64 id) {
    mId = id;
}
[[gnu::noinline]] Controller::~Controller() {};
}  // namespace ksys

namespace ksys::game {

void GameToolBase::update() {}

s32 GameToolBase::calcInput() {  // m2
    return 0;
}

void GameToolBase::calcCameraMaybe(long par2, long par3, long par4) {
    // copyLookAtCameraNormalizeUp(par2, par4);
    // copyLookAtCameraNormalizeUp(par3, par4);
}

s32 GameToolBase::onActivateMaybe() {
    return 1;
}

void GameToolBase::onDeactivateMaybe() {}

void GameToolBase::m6_null() {}

void GameToolBase::m7_null() {}

void GameToolBase::m8_null() {}

void GameToolBase::draw() {}

void GameToolBase::m10_null() {}

void GameToolBase::m11_null(char* cstr, bool par2) {}

}  // namespace ksys::game

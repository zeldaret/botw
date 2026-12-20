
#include "KingSystem/ActorSystem/actCommonDamageStatus.h"

namespace uking::act {

int OneTimeDamageStatus::init() {
    return 1;
}

void OneTimeDamageStatus::reset() {
    _68 = 0;
    mFlags_8.makeAllZero();
}

void OneTimeDamageStatus::updateStatus() {
    if (isChemicalStoppedByEvent()) {
        return;
    }
    updateChemicalStatus();
    updateWaterEnvironmentStatus();
    updateGrudgeContactStatus();
    updateWeatherStatus();
    updateWaterEnvironmentStatusTimer();
    updateGrudgeStatusTimer();
    updateWeatherStatusTimer();
}

void OneTimeDamageStatus::endStatus(int flags) {
    mFlags_8.resetBit(flags);
}

bool OneTimeDamageStatus::receiveMessage(ksys::Message* msg) {
    return mDamageFieldReceiver_30.receive(msg);
}

int CommonDamageStatus::init() {
    return 1;
}

void CommonDamageStatus::reset() {
    auto actor = mActor_10;
    mFlags_8.makeAllZero();
    _c0 = false;
    _c1 = false;
    auto chemical = actor->getChemicalStuff();
    if (chemical) {
        chemical->setNoFreeze(0);
        chemical->setNoElectric(0);
        chemical->setNoBurn(0);
    }
    _138 = false;
    _cc = 1.0;
    _c4 = 1.0;
    _c8 = 1.0;
    _d0 = 1.0;
    _d4 = 1.0;
    _d8 = 1.0;
    _dc = 1.0;
    _e0 = 1.0;
    _e4 = 1.0;
    _e8 = 1.0;
    _ec = 1.0;
    _f0 = 1.0;
    _30 = 0;
}

void CommonDamageStatus::updateStatus() {
    checkStatusStartConditions();
    updateFireIceElectricStatusTimers();
    updateEnvironmentStatusDamage();
    updateCurseContinuousDamage();
}

// NON_MATCHING: Mising DamageParam
// void CommonDamageStatus::canStartBurn() {
//     if (!isStatusTypeDisabled(2)) {
//         auto par = getDamageParam();
//         if (par) {
//             return true;  // par + 0x9e8 != 0;
//         }
//     }
//     return false;
// }

}  // namespace uking::act

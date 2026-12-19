
#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actDynamicActor.h"
#include "KingSystem/ActorSystem/actElementalCondition.h"
#include "KingSystem/ActorSystem/actMessageReceiver.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Chemical {
public:
    void setNoFreeze(bool flag);
    void setNoBurn(bool flag);
    void setNoElectric(bool flag);
};
}  // namespace ksys::act

namespace uking::act {

class MessageReceiverSetActorFlag;

class CommonDamageStatus : public ElementalCondition {
    // size 0x140 (Ememy::createDamageStatus)
public:
    SEAD_RTTI_OVERRIDE(CommonDamageStatus, ElementalCondition)
    CommonDamageStatus() = default;
    virtual ~CommonDamageStatus() = default;

    int init() override;    // vt4
    void reset() override;  // vt5
    // update
    // updateFromActor
    bool receiveMessage(ksys::Message* msg) override;  // vt8
    void updateStatus() override;                      // vt10

    virtual bool isOwnerInAir();                  // vt14
    virtual bool hasLeftEnvironment();            // vt15
    virtual bool cancEndChemicalStatus(int par);  // vt16
    virtual bool isStatusTypeDisabled(int par);   // vt17
    virtual void startElectricShockStatus();      // vt18
    virtual void startFrozenStatus();             // vt19
    virtual void checkStatusStartConditions();    // vt20

    void updateFireIceElectricStatusTimers();
    void updateEnvironmentStatusDamage();
    void updateCurseContinuousDamage();

    int _1c;
    int _20;
    int _24;
    int _28;
    int _2c;
    int _30;
    int _34;
    float _38;
    int _3c;
    int _40;
    int _44;
    int _48;
    int _4c;
    MessageReceiverDamageField mDamageFieldReceiver_50;
    MessageReceiverGerudoHeroSoulGift mGerudoHeroSouldGift_88;
    bool _c0;
    bool _c1;
    u8 _c2;
    u8 _c3;
    float _c4;
    float _c8;
    float _cc;

    float _d0;
    float _d4;
    float _d8;

    float _dc;
    float _e0;
    float _e4;

    float _e8;
    float _ec;
    float _f0;

    int _f4;
    int _f8;
    int _fc;
    int _100;
    int _104;
    int _108;
    int _10c;
    int _110;
    int _114;
    int _118;
    int _11c;
    int _120;
    int _124;
    int _128;
    int _12c;
    int _130;
    int _134;
    bool _138;
    bool _139;
    bool _13a;
    u8 _13b;
    int _13c;
};

// CLASS_SIZE_TEMPLATE
// CLASS_SIZE_IMPL(CommonDamageStatus)

KSYS_CHECK_SIZE_NX150(CommonDamageStatus, 0x140);  // 320

class OneTimeDamageStatus : public ElementalCondition {
    // size 0x70 (Ememy::createDamageStatus)
public:
    SEAD_RTTI_OVERRIDE(OneTimeDamageStatus, ElementalCondition)

    OneTimeDamageStatus() = default;
    virtual ~OneTimeDamageStatus() = default;

    int init() override;
    void reset() override;
    void updateStatus() override;
    void endStatus(int type) override;
    bool receiveMessage(ksys::Message* msg) override;

    bool isChemicalStoppedByEvent();

    void updateChemicalStatus();
    void updateWaterEnvironmentStatus();
    void updateGrudgeContactStatus();
    void updateWeatherStatus();
    void updateWaterEnvironmentStatusTimer();
    void updateGrudgeStatusTimer();
    void updateWeatherStatusTimer();

    int _1c;
    int _20;
    int mInterval_24;
    int mTimer_28;
    int _2c;
    // This is incorrect,this should be templated ???
    MessageReceiverSetActorFlag mDamageFieldReceiver_30;
    bool _68;
    int _6c;
};
KSYS_CHECK_SIZE_NX150(OneTimeDamageStatus, 0x70);  // 112

}  // namespace uking::act

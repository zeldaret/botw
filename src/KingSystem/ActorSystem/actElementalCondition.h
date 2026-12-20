#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class SensorAttackInfo {
public:
    bool hasAttackType(int flag);
};

bool getAttackChemicalElementInfo(void* par1, ksys::act::Chemical* par2, SensorAttackInfo* info,
                                  void* par4);

// 0x800 Curse (Grudge)

// 0xb (11) Curse / Grudge

class ElementalCondition {
public:
    SEAD_RTTI_BASE(ElementalCondition)
    ElementalCondition() = default;
    virtual ~ElementalCondition() = default;

    virtual int init();      // vt4   0x4
    virtual void reset();    // vt5   0x5
    virtual void update() {  // vt6   0x6
        if (mFlags_a.isOff(0x3)) {
            updateStatus();
        }
        mFlags_a.reset(0x24);
    }
    virtual void updateFromActor();                   // vt7   0x7
    virtual bool receiveMessage(ksys::Message* msg);  // vt8   0x8
    virtual bool isStatusUpdateSuspended() {          // vt9   0x9
        return 0;
    }
    virtual void updateStatus();                // vt10  0xa
    virtual void setChemicalImmune(bool flag);  // vt11  0xb
    virtual void startStatus();                 // vt12  0xc
    virtual void endStatus(int type);           // vt13  0xd

    ksys::res::DamageParam* getDamageParam();
    void requestDamage(u64 par);
    void addLifeClamped(int par);
    void endEnvironmentStatuses();
    void endCurseStatus();
    void updateDamageStatusChemicalElement();
    void setInvincible(bool par);

    sead::BitFlag<u16> mFlags_8;
    sead::BitFlag<u8> mFlags_a;
    u8 mFlags_b;
    int _c;
    ksys::act::Actor* mActor_10;
    int _18;
};

bool isInWaterIce(int par);
bool isInWaterHot(int par);
void isChemicalStoppedByEvent();

}  // namespace uking::act


#include "KingSystem/ActorSystem/actElementalCondition.h"
#include "KingSystem/ActorSystem/actDynamicActor.h"

namespace uking::act {

int ElementalCondition::init() {
    return 1;
}

void ElementalCondition::reset() {}

// void ElementalCondition::update() {
//     if (mFlags_a.isOff(0x3)) {
//         updateStatus();
//     }
//     mFlags_a.set(0xdb);
// }

// NON_MATCHING: Unimplemented
void ElementalCondition::updateFromActor() {}

bool ElementalCondition::receiveMessage(ksys::Message* msg) {
    return 0;
}

void ElementalCondition::updateStatus() {}

void ElementalCondition::setChemicalImmune(bool flag) {}

void ElementalCondition::startStatus() {}

void ElementalCondition::endStatus(int type) {}

ksys::res::DamageParam* ElementalCondition::getDamageParam() {
    if (mActor_10 && mActor_10->getParam()) {
        return mActor_10->getParam()->getRes().mDamageParam;
    }
    return 0;
}

void ElementalCondition::requestDamage(u64 flag) {
    DamageManagerBase* mgr = 0;
    if ((mgr = sead::DynamicCast<DamageManagerBase>(mActor_10->getDamageMgr()))) {
        // dynamic_cast into damagemgr
        mgr->applyRequestedDamage(flag);
    }
}

void ElementalCondition::addLifeClamped(int extra_life) {
    auto actor = mActor_10;
    s32* life = actor->getLife();
    if (life) {
        s32 maxLife = actor->getMaxLife();
        *life += extra_life;
        if (*life <= maxLife) {
            if (*life > -1) {
                return;
            }
            maxLife = 0;
        }
        *life = maxLife;
    }
}

void ElementalCondition::endEnvironmentStatuses() {
    endStatus(7);
    endStatus(8);
    endStatus(9);
    endStatus(10);
}

void ElementalCondition::endCurseStatus() {
    endStatus(11);
}

// NON_MATCHING: Calls to getAttackChemicalElementInfo are incorrect
void ElementalCondition::updateDamageStatusChemicalElement() {
    auto actor = mActor_10;
    _18 = -1;
    auto mgr = actor->getDamageMgrDerived();
    int local48 = 0;
    int local70 = 0;

    auto chemical = actor->getChemicalStuff();
    if (!chemical) {
        return;
    }

    s32 iVar5 = 0;
    if (!mgr || ((iVar5 = mgr->_6c, iVar5 < 0))) {
        iVar5 = -1;
    } else {
        auto iVar1 = actor->getNumSensorAttackInfo();
        if (iVar1 > iVar5) {
            auto info = (SensorAttackInfo*)actor->getSensorAttackInfo(mgr->_6c);
            auto atk = actor->isSilentKillAttack(info);
            if (!atk && getAttackChemicalElementInfo(&local70, chemical, info, &local48)) {
                _18 = iVar5;
                return;
            }
        }
    }
    auto iVar1 = actor->getNumSensorAttackInfo();
    if (iVar1 > 0) {
        int i = 0;
        while (i < iVar1) {
            if (iVar5 != i) {
                auto info = (SensorAttackInfo*)actor->getSensorAttackInfo(i);
                auto atk = info->hasAttackType(0x800);
                // s32 local70;
                // s32 local48;
                if (atk && !actor->isSilentKillAttack(info) &&
                    getAttackChemicalElementInfo(&local70, chemical, info, &local48)) {
                    _18 = i;
                    return;
                }
            }
            i += 1;
        }
    }
}

void ElementalCondition::setInvincible(bool flag) {
    if (flag) {
        if (mFlags_a.isOn(1)) {
            return;
        }
        for (int i = 0; i < 12; i++) {
            endStatus(i);
        }
    } else if (mFlags_a.isOff(1)) {
        return;
    }
    setChemicalImmune(flag);
    mFlags_a.change(1, flag);
}

}  // namespace uking::act

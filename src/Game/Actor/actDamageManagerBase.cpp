#include "Game/Actor/actDamageManagerBase.h"
#include "KingSystem/AOC/aocHardModeManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actLifeRecoveryInfo.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGeneral.h"

namespace uking::act {

// Compiler seems to combine zero(0) writes to (0x0 ,0x8) and (0x10, 0x18)
// when writing the vtable and Actor.
// The original Compiler writes (0x8, 0x10) in one 'stp', and writes 0x0 and 0x18 individually with
// 'str'. The rest seems to fall out of sync due to that, but it's otherwise functionally the same.
// NON_MATCHING: Incorrect order.
DamageManagerBase::DamageManagerBase(ksys::act::Actor* actor) : IDamageManager(actor) {}

u32 DamageManagerBase::getDamage() {
    u32 result;
    if (canTakeDamage())
        result = mDamage;
    else
        result = 0LL;

    return result;
}

bool DamageManagerBase::applyDamage(s32& life) {
    auto* param_list = mActor->getParam()->getRes().mGParamList;

    const ksys::res::GParamListObjectGeneral& params = *param_list->getGeneral();
    if (params.mIsLifeInfinite.ref()) {
        // Since life is infinite, we don't need to modify the damage or life.
        // But we still call the "callback" as if damage was done.
        onApplyDamage();
        return false;
    }

    s32 damage = getDamage();
    if (damage >= 1) {
        if (ksys::act::isPlayerProfile(mActor)) {
            if (getAttacker()->hasProc()) {
                tryBuffDamage(damage);
            }
        }
    }

    tryApplyDamageRecovery(damage);

    // Actually deal damage
    onApplyDamage();
    f32 old_life = life;
    life = std::max(0, life - damage);
    bool did_damage = old_life != life;

    return did_damage;
}

void DamageManagerBase::tryBuffDamage(s32& damage) {
    if (!ksys::aoc::HardModeManager::instance()) {
        return;
    }

    if (!ksys::aoc::HardModeManager::instance()->checkFlag(
            ksys::aoc::HardModeManager::Flag::EnableHardMode)) {
        return;
    }

    if (!ksys::aoc::HardModeManager::instance()->isHardModeChangeOn(
            ksys::aoc::HardModeManager::HardModeChange::ApplyDamageMultiplier)) {
        return;
    }

    ksys::act::ActorLinkConstDataAccess acc;
    ksys::act::acquireActor(getAttacker(), &acc);
    if (ksys::aoc::HardModeManager::shouldApplyMasterModeDamageMultiplier(acc)) {
        ksys::aoc::HardModeManager::buffDamage(damage);
    }
}

void DamageManagerBase::tryApplyDamageRecovery(s32& damage) {
    if (!ksys::aoc::HardModeManager::instance()) {
        return;
    }

    if (!ksys::aoc::HardModeManager::instance()->checkFlag(
            ksys::aoc::HardModeManager::Flag::EnableHardMode)) {
        return;
    }

    if (!ksys::aoc::HardModeManager::instance()->isHardModeChangeOn(
            ksys::aoc::HardModeManager::HardModeChange::EnableLifeRegen)) {
        return;
    }

    if (!mActor->getLifeRecoverInfo()) {
        return;
    }

    // Take damage from extra HP1, and modify damage.
    // Returns true if damage remains? No more regen?
    ksys::act::LifeRecoverInfo* life_recovery_info = mActor->getLifeRecoverInfo();
    if (life_recovery_info->onApplyDamage(damage)) {
        // Update flags and counter.
        life_recovery_info->resetRecoverTimer();
    }
}

s32 DamageManagerBase::getNumCallbacks() {
    // More like number of supported event types, than number of callbacks.
    // These seem to return a fixed number for each different DamageManager class.
    return 0;
}

bool DamageManagerBase::initCallbacks(sead::Heap*) {
    // Does nothing in the Base class, and doesn't seem like any of the known classes actually
    // override this yet.
    return true;
}

bool DamageManagerBase::allocForcedDamage(sead::Heap* heap) {
    mPendingForcedDamage = new (heap) ForcedDamage;
    if (!mPendingForcedDamage) {
        return false;
    }

    mCurrentForcedDamage = new (heap) ForcedDamage;
    return mCurrentForcedDamage != nullptr;
}

void DamageManagerBase::preDelete1() {
    if (mPendingForcedDamage) {
        delete mPendingForcedDamage;
        mPendingForcedDamage = nullptr;
    }
    if (mCurrentForcedDamage) {
        delete mCurrentForcedDamage;
        mCurrentForcedDamage = nullptr;
    }
}

bool DamageManagerBase::canTakeDamage() {
    u32 damageTypeMaybe = getDamageFromTypeIndex(getField50());
    if (!DamageInfoMgr::instance()) {
        return false;
    }

    s32 idx = mDamageReactionTableStuff;
    if (idx < 0) {
        return false;
    }

    if (!DamageInfoMgr::instance()->getDamagesArray().isBufferReady()) {
        return false;
    }

    DamageInfoMgr::DamageItem& item = DamageInfoMgr::instance()->getDamagesArray()[idx];
    return item.mCanTakeDamageFromType[damageTypeMaybe] & 0x1;
}

void DamageManagerBase::handleDamageForPlayer(u32* a2, u32* a3, u32* a4, u32* a5, u32* a6) {
    ForcedDamage* forced_damage = sead::DynamicCast<ForcedDamage>(mCurrentForcedDamage);
    if (!forced_damage) {
        return;
    }

    *a2 = forced_damage->mDamage;
    *a3 = forced_damage->mField_C;
    *a5 = forced_damage->mDamageKind;
    *a6 = forced_damage->mDamageReaction;
    *a4 = forced_damage->mMinShieldDmg;
}

bool DamageManagerBase::addDamage(s64, s32 damage, s32 df48, s32 minDmg, s32 f50, s32 f54,
                                  s32 f40) {
    mDamage += damage;
    mField_48 += df48;
    mMinDmg += minDmg;

    if (mField_54 >= f54) {
        return false;
    }

    mField_50 = f50;
    mField_54 = f54;
    mField_40 = f40;

    return true;
}

s32 DamageManagerBase::getDamageFromTypeIndex(s32 damageTypeMaybe) {
    if (damageTypeMaybe == 3) {
        return 2;
    }

    return 0;
}

void ForcedDamage::combine(ksys::act::IForcedDamage* other) {
    ForcedDamage* other_damage = sead::DynamicCast<ForcedDamage>(other);
    if (!other_damage) {
        return;
    }

    mDamage += other_damage->mDamage;
    mField_C += other_damage->mField_C;
    mMinShieldDmg += other_damage->mMinShieldDmg;
    if (mDamageReaction < other_damage->mDamageReaction) {
        mDamageKind = other_damage->mDamageKind;
        mDamageReaction = other_damage->mDamageReaction;
    }
}

}  // namespace uking::act

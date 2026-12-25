#include "Game/Actor/actDamageMgr.h"

namespace uking::act {

void ForcedDamageEx::reset() {
    mFlags = 0;
    mHasDirection = false;

    ForcedDamage::reset();
}

void ForcedDamageEx::combine(ksys::act::IForcedDamage* other) {
    ForcedDamageEx* other_damage = sead::DynamicCast<ForcedDamageEx>(other);
    if (!other_damage) {
        ForcedDamage::combine(other);
        return;
    }

    mFlags |= other_damage->mFlags;
    ForcedDamage::combine(other);
    if (mDamageReaction == other_damage->mDamageReaction && other_damage->mHasDirection) {
        mHasDirection = true;
        mDirection = other_damage->mDirection;
        mDirectionScale = other_damage->mDirectionScale;
    }
}

}  // namespace uking::act

#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <container/seadTreeMap.h>
#include <heap/seadDisposer.h>
#include "KingSystem/Resource/resResourceBinder.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

struct CookArg;
struct CookIngredient;

enum class CookEffectId : s32 {
    None = -1,
    LifeRecover = 1,
    LifeMaxUp = 2,
    ResistHot = 4,
    ResistCold = 5,
    ResistElectric = 6,
    AttackUp = 10,
    DefenseUp = 11,
    Quietness = 12,
    MovingSpeed = 13,
    GutsRecover = 14,
    ExGutsMaxUp = 15,
    Fireproof = 16,
};

struct CookItem {
    CookItem();

    void reset();
    void copy(CookItem& to) const;

    sead::FixedSafeString<64> actor_name{""};
    sead::SafeArray<sead::FixedSafeString<64>, 5> ingredients;
    f32 life_recover{};
    s32 effect_time{};
    s32 sell_price{};
    CookEffectId effect_id = CookEffectId::None;
    /// Can refer to life bonus, stamina recover, or stamina bonus, depending on `effect_id`.
    f32 vitality_boost{};
    bool is_crit{};
};
KSYS_CHECK_SIZE_NX150(CookItem, 0x228);

class CookingMgr {
    SEAD_SINGLETON_DISPOSER(CookingMgr)
public:
    static constexpr s32 NumIngredientsMax = 5;
    static constexpr s32 NumEffects = 13;
    static constexpr s32 NumEffectSlots = 17;

    struct Ingredient {
        u32 name_hash{};
        const CookIngredient* arg{};
        bool used_in_recipe{};
        al::ByamlIter actor_data{};
    };

    using IngredientArray = sead::SafeArray<Ingredient, NumIngredientsMax>;

    struct BoostArg {
        bool always_boost = false;
        bool enable_random_boost = false;
    };

    CookingMgr();
    ~CookingMgr();

private:
    struct CookingEffectEntry {
        int boost_time = 0;
        int max = 0;
        int min = 0;
        float multiplier = 1.0f;
        int ssa = 1;
    };

    void cookFail(CookItem& cook_item);
    void cookFailForMissingConfig(CookItem& cook_item, const sead::SafeString& actor_name);
    void cookCalcCritBoost(const IngredientArray& ingredients, CookItem& cook_item,
                           const BoostArg* boost_arg) const;
    void cookHandleMonsterExtract(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookHandleCrit(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookCalcSpiceBoost(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookCalcItemPrice(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookCalcIngredientsBoost(const IngredientArray& ingredients, CookItem& cook_item) const;
    void cookCalcRecipeBoost(const al::ByamlIter& recipe_iter, CookItem& cook_item) const;

    void cookAdjustItem(CookItem& cook_item) const;

    bool findIngredientByName(IngredientArray& ingredients, u32 name_hash,
                              int num_ingredients) const;
    bool findIngredientByTag(IngredientArray& ingredients, u32 tag_hash, int num_ingredients) const;

    bool isCookFailure(const CookItem& cook_item) const;
    bool isMedicine(const CookItem& cook_item) const;
    bool hasMonsterExtract(const IngredientArray& ingredients) const;

    CookingEffectEntry& getCookingEffectEntry(CookEffectId id) {
        return mCookingEffectEntries[(int)id];
    }
    const CookingEffectEntry& getCookingEffectEntry(CookEffectId id) const {
        return mCookingEffectEntries[(int)id];
    }

    CookEffectId getCookEffectId(u32 name_hash) const;
    CookEffectId getCookEffectIdFromTreeMap(u32 name_hash) const;

public:
    CookEffectId getCookEffectIdByName(const sead::SafeString& effect_name) const;

    void init(sead::Heap* heap);

    bool cook(const CookArg& arg, CookItem& cook_item, const BoostArg& boost_arg);

    void resetArgCookData(CookArg& arg,
                          const sead::Buffer<sead::FixedSafeString<64>>& ingredient_names,
                          int num_ingredients, CookItem& cook_item) const;

    void
    prepareCookArg(CookArg& arg,
                   const sead::SafeArray<sead::FixedSafeString<64>, NumIngredientsMax>& item_names,
                   int num_items, CookItem& cook_item) const;

    bool cookWithItems(const sead::SafeString& item1, const sead::SafeString& item2,
                       const sead::SafeString& item3, const sead::SafeString& item4,
                       const sead::SafeString& item5, CookItem& cook_item,
                       const CookingMgr::BoostArg& boost_arg);

    void setCookItem(const CookItem& from);
    void resetCookItem();
    void getCookItem(CookItem& to) const;

private:
    al::ByamlIter* mConfig = nullptr;

    ksys::res::ResourceBinder mResHandle;

    sead::FixedSafeString<64> mFailActorName;
    sead::FixedSafeString<64> mFairyTonicName;
    sead::FixedSafeString<64> mMonsterExtractName;

    u32 mFailActorNameHash = 0;
    u32 mFairyTonicNameHash = 0;
    u32 mMonsterExtractNameHash = 0;

    f32 mLifeRecoverMultiplier = 1.0f;
    f32 mFailActorLifeRecoverMultiplier = 1.0f;
    s32 mFailActorLifeRecover = 4;
    s32 mStoneFoodActorLifeRecover = 1;
    s32 mCritEffectTime = 300;

    sead::SafeArray<CookingEffectEntry, NumEffectSlots> mCookingEffectEntries;

    sead::SafeArray<f32, NumIngredientsMax> mIngredientNumMultipliers;

    sead::SafeArray<s32, NumIngredientsMax> mIngredientNumSuccessRates;

    CookItem mCookItem;

    sead::FixedTreeMap<u32, CookEffectId, NumEffects> mCookingEffectNameIdMap{};
};
KSYS_CHECK_SIZE_NX150(CookingMgr, 0x7D8);

struct CookIngredient {
    sead::FixedSafeString<64> name{""};
    int count{};
};
KSYS_CHECK_SIZE_NX150(CookIngredient, 0x60);

struct CookArg {
    sead::SafeArray<CookIngredient, CookingMgr::NumIngredientsMax> ingredients;
};
KSYS_CHECK_SIZE_NX150(CookArg, 0x1E0);

}  // namespace uking

#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/gameItemUtils.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::frm {
class ActorInstParamPack;
class BaseProcHandle;
}  // namespace ksys::frm

namespace uking {
enum class CreateEquipmentSlot : u8;
}  // namespace uking

namespace uking::ui {
class PouchItem;
}  // namespace uking::ui

namespace uking::act {

struct WeaponModifierInfo;
void requestCreateWeaponByRawLife(const char* actor_class, const sead::Matrix34f& matrix, f32 scale,
                                  sead::Heap* heap, ksys::frm::BaseProcHandle* handle, s32 life,
                                  bool is_player_put, const WeaponModifierInfo* modifier,
                                  s32 task_lane_id, s32 res_lane_id);

int getWeaponGeneralLife(const char* name);

bool isOneHitObliteratorActorName(const sead::SafeString& name);

void addItemForDebug(const sead::SafeString& name, int value);

// 710073c5b4
void spawnDroppedInventoryItem(const char* name, sead::Heap* heap, int life,
                               SleepAfterInit sleep_after_init,
                               const WeaponModifierInfo* weapon_modifiers,
                               SpawnViaCarryBox spawn_via_carry_box, float rotate_y,
                               float rotate_z);

// Applies actor's DropFromPorchRot, then raycasts down to rest it on the ground, falling back
// to a spot near the player if the resting spot is obstructed.
void dropActorFromPorchCalculateMtx(sead::Matrix34f* mtx, ksys::act::Actor* actor);

// Settles `pos` onto the ground below it, then pulls the result 25% back towards the player.
// Returns false if the player can't see the settled spot.
bool calcValidDropPosition(sead::Vector3f* out_pos, const sead::Vector3f& pos);

}  // namespace uking::act

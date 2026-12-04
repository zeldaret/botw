#pragma once

#include <math/seadMatrix.h>

namespace ksys::act {
class Actor;
}

namespace uking::act {

// Snaps drop_pos to the ground.
// Returns whether the position was successfully snapped to the ground.
//
// RESEARCH NOTE (please move to implementation once implemented):
// If something is in the way between the player and the
// dropped item, the position is pulled back towards the player.
bool adjustItemDropPosToGround(sead::Vector3f& result_pos, const sead::Vector3f& drop_pos);

// Calculates where to place an actor that is dropped from the pouch (inventory).
// drop_mtx should be the actor's current matrix (e.g. at the player) when called,
// and is updated in place to the matrix the actor should be dropped at.
//
// RESEARCH NOTE (please move to implementation once implemented):
// drop_mtx is rotated by a rotation (in degrees) from the actor's params, then its
// translation is moved to a suitable drop position near the original translation,
// found with raycasts (using the actor's physics AABB if it has a main body).
void dropActorFromPorchCalculateMtx(sead::Matrix34f& drop_mtx, ksys::act::Actor* actor);

}  // namespace uking::act

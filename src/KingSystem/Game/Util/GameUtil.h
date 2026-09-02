#pragma once

#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
class PreActor;
}  // namespace ksys::act

namespace ksys::phys {
class RayCast;
}  // namespace ksys::phys

namespace ksys::game {

bool printDebugMsg(act::PreActor* object, const sead::SafeString& msg, const char* config_name);
bool printDebugMsg(act::Actor* actor, const sead::SafeString& msg, const char* config_name);

void enableRayCastGroundAndTreeLayers(phys::RayCast* ray_cast);
void enableRayCastGroundTreeObjectRopeAndNPCLayers(phys::RayCast* ray_cast);

}  // namespace ksys::game

#include "KingSystem/Game/Util/GameUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Physics/System/physRayCast.h"

namespace ksys::game {

bool printDebugMsg(act::PreActor* object, const sead::SafeString& msg, const char* config_name) {
    if (object == nullptr)
        return false;

    map::makeProjectMapMuuntPath(sead::FixedSafeString<0x200>(), object);
    return true;
}

bool printDebugMsg(act::Actor* actor, const sead::SafeString& msg, const char* config_name) {
    act::PreActor* o = actor->getMapObject();
    if (o == nullptr)
        return false;

    map::makeProjectMapMuuntPath(sead::FixedSafeString<0x200>(), o);
    return true;
}

void enableRayCastGroundAndTreeLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundRough);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundSmooth);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityTree);
}

void enableRayCastGroundTreeObjectRopeAndNPCLayers(phys::RayCast* ray_cast) {
    ray_cast->enableLayer(phys::ContactLayer::EntityNPC);
    ray_cast->enableLayer(phys::ContactLayer::EntityGround);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundRough);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundSmooth);
    ray_cast->enableLayer(phys::ContactLayer::EntityGroundObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityTree);
    ray_cast->enableLayer(phys::ContactLayer::EntityObject);
    ray_cast->enableLayer(phys::ContactLayer::EntitySmallObject);
    ray_cast->enableLayer(phys::ContactLayer::EntityRope);
}

}  // namespace ksys::game

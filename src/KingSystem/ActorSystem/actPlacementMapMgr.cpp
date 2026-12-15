#include "KingSystem/ActorSystem/actPlacementMapMgr.h"

namespace ksys::act {

PlacementMap& PlacementMapMgr::getMap(u32 index) {
    return mMaps[index];
}

}  // namespace ksys::act

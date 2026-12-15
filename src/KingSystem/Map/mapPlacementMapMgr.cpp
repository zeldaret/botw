#include "KingSystem/Map/mapPlacementMapMgr.h"
#include "KingSystem/Map/mapPlacementMap.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace ksys::map {

PlacementMapArray::PlacementMapArray(PlacementActors* pa) : mPa{pa} {}

// NON_MATCHING: Unfinished and the function is big
PlacementMapMgr::PlacementMapMgr(sead::Heap* heap, MapProperties* props, PlacementActors* pa,
                                 Placement18* p18)
    : mMapProps{props}, mMapArray{pa} {
    auto type = mMapProps->getType();
    mIsShrineOrDivineBeast = (type == 1 || type == 2);
    mIsShrine = type == 1;
    auto open = mMapProps->isOpenWorld();
    if (open) {
    }
    mMapArray.mMaps.allocBuffer(mMaps.size(), heap, 8);
    mMapArray.mPtrs.allocBuffer(mMaps.size(), heap, 8);
    if (mMaps.size()) {
        for (auto& map : mMaps) {
            map.initFromMgr(pa, this, p18);
        }
    }
}

PlacementMap& PlacementMapMgr::getMap(u32 index) {
    return mMaps[index];
}

void PlacementMapMgr::unloadMapsThatAreTooFar() {
    auto nMaps = mMapArray.mMaps.size();
    if (nMaps) {
        s32 j = 0;
        while (j < nMaps) {
            PlacementMap* map = mMapArray.mMaps[j];
            if (map->distanceToCurrentMapUnit() > 1 && map->dynamicGroupIdx() > -1) {
                map->unload();
                map->setInitStatus(PlacementMap::InitStatus::StaticLoaded);
                nMaps = mMapArray.mMaps.size();
            }
            j += 1;
        }
    }
}

void PlacementMapMgr::updateNeedLoadDynMapCounts(int px, int pz) {
    s32 needMap = 0;
    s32 needPhysics = 0;

    for (int j = 0; j < mMapArray.mMaps.size(); j++) {
        auto map = mMapArray.mMaps[j];
        auto index = map->folderAndFile().findIndex("_DistanceView");
        if (index == -1 && !map->mubinPath().isEmpty() && map->distanceToCurrentMapUnit() < 2) {
            if (map->initStatus() < PlacementMap::InitStatus::DynamicLoaded) {
                needMap += 1;
            }
            if (map->initStatus() == PlacementMap::InitStatus::DynamicLoaded) {
                for (int k = 0; k < 4; k++) {
                    auto near = map->isPosNearQuadrantCenter((float)px, (float)pz, k);
                    if (near && map->res().mBuffer[k].mStatus < PlacementMap::HkscRes::Status::_2) {
                        needPhysics += 1;
                    }
                }
            }
        }
    }
    mNeedLoadDynMap = needMap;
    mNeedLoadDynMapPhysics = needPhysics;
}

bool PlacementMapMgr::isStaticCompoundAddedAtPos(sead::Vector3f& pos, bool flag) {
    int tz = 4;
    int tx = 5;
    int x, z;

    if (mMapProps->getType() != MapType::Indoor && mMapProps->getType() != MapType::Dungeon) {
        x = (int)pos.x + 5000;  // Shift to all Positive
        z = (int)pos.z + 4000;  //
        tx = x / 1000;          // Scale to Map Number
        tz = z / 1000;
        if (!(-1 < (tx | tz) && x < 10000 && z < 8000)) {
            return flag;
        }
    }

    auto map = &mMaps[(tz + tx * 8) & 0xff];
    return map->isDynamicLoaded(pos);
}

void PlacementMapMgr::removeInnerData() {
    for (int j = 0; j < mMaps.size(); j++) {
        (&mMaps[j])->cleanupPhysics();
        if ((&mMaps[j])->dynamicGroupIdx() > -1) {
            (&mMaps[j])->unload();
        }
    }

    mFarActorMerge->cleanup();
    mNeedLoadDynMap = 0;
    mNeedLoadDynMapPhysics = 0;
}

void PlacementMapMgr::initStaticMaps(sead::Heap* heap) {
    loadStaticMaps_();
    parseStaticMaps_(heap);
    sead::FixedSafeString<64> mapType;
    mMapProps->getMapType(mapType);
    mFarActorMerge->stubbed(mapType, heap);
}

void PlacementMapMgr::addPlacementRoutesToTeraScene(ksys::tera::System& tera) {
    for (int j = 0; j < mMaps.size(); j++) {
        auto map = &mMaps[j];
        for (int i = 0; i < map->numRoutes(); i++) {
            tera.addPlacementRoute(map->route(i));
        }
    }
}

void PlacementMapMgr::removeAllRoutesFromScene(ksys::tera::System& tera) {
    for (int j = 0; j < mMaps.size(); j++) {
        auto map = &mMaps[j];
        for (int i = 0; i < map->numRoutes(); i++) {
            tera.removePlacementRoute(map->route(i));
        }
    }
}

void PlacementMapMgr::updateHkscLoadStatuses() {
    auto mgr = PlacementMgr::instance();
    for (int i = 0; i < mMaps.size(); i++) {
        auto map = &mMaps[i];
        if (map->initStatus() == PlacementMap::InitStatus::_4 && mgr->someFlagCheck() == 0) {
            map->clearDynamicObjReferences();
            map->setInitStatus(PlacementMap::InitStatus::_5);
        }
        for (int j = 0; j < 4; j++) {
            if (map->res()[j].mStatus == PlacementMap::HkscRes::Status::_2) {
                if (map->addStaticCompoundToWorld(j)) {
                    map->setResStatus(j, PlacementMap::HkscRes::Status::_3);
                }
            }
            if (  //(map->res()[j].mStatus == PlacementMap::HkscRes::Status::_2) ||
                (map->res()[j].mStatus == PlacementMap::HkscRes::Status::_4 &&
                 map->removeStaticCompoundFromWorld(j, 0))) {
                map->setResStatus(j, PlacementMap::HkscRes::Status::_5);
            }
        }
    }
}

s32 sort_dist(const PlacementMap* a, const PlacementMap* b) {
    auto ad = a->distanceToCurrentMapUnit();
    auto bd = b->distanceToCurrentMapUnit();
    if (ad < bd) {
        return -1;
    } else if (ad > bd) {
        return 1;
    }
    return 0;
}

// NON_MATCHING: Possibly missing a sort method
void PlacementMapMgr::updateMapArrayPtrsForPosition(int px, int pz) {
    if (mIsShrineOrDivineBeast) {
        pz = 4;
        px = 5;
    }
    for (s32 i = 0; i < 10; i++) {
        u32 dx = abs(px - i);
        for (s32 j = 0; j < 8; j++) {
            u32 dz = abs(pz - j);
            auto map = &mMaps[j];
            dz = std::max(dz, dx);
            map->setDistanceToCurrentMapUnit(dz);
            mMapArray.mMaps.pushBack(map);
        }
    }
    for (int i = 0; i < mMapProps->isOpenWorld(); i++) {
        auto map = &mMaps[i];
        auto v1 = mMapProps->m9(i);
        auto v2 = 1;
        if (v1 != 1) {
            v2 = -1;
        }
        map->setDistanceToCurrentMapUnit(v2);
        mMapArray.mMaps.pushBack(map);
    }
    if (mMapArray.mMaps.size() == 1) {
        return;
    }

    // Remainder looks like sorting on mDistanceToCurrentMapUnit?
}
// NON_MATCHING: Unknown member _28
// void PlacementMapMgr::loadStaticMaps_() {}

// NON_MATCHING: Unknown member _28
/*
void PlacementMapMgr::parseStaticMaps_(sead::Heap* heap) {
for (int i = 0; i < mMaps.size(); i++) {
    auto map = &mMaps[i];
    if (!map->staticMapLoaded()) {
        if (mMapArray._28) {
            if (*mMapArray._28 == map->mubinPath()) {
                // Mismatch here on _28 Looks to me a list or offset list with safestring
                // members
            }
        }
        sead::FixedSafeString<128> path;
        sead::FixedSafeString<64> mapType;
        mMapProps->getMapType(mapType);
        mapType.cstr();
        path.format("Placement/%s.bplacement", &mapType);
    }
    u8 data = 0;
HELL:
    map->parseStaticMap_(heap, &data);
}
if (mMapArray.mP18) {
    // mMapArray.mP18.parseRailJunctions(heap);
}
}
*/

}  // namespace ksys::map

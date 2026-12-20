#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include "KingSystem/Map/mapMapProperties.h"
#include "KingSystem/Map/mapPlacementMap.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class FarActorMerge {
public:
    void cleanup();
    void stubbed(sead::BufferedSafeString& mapType, sead::Heap* heap);
};
}  // namespace ksys::act

namespace ksys::map {

class Placement18;
class PlacementActors;

class PlacementMap;

class PlacementMapArray {
public:
    PlacementMapArray(PlacementActors* pa);
    ~PlacementMapArray() = default;

    sead::PtrArray<PlacementMap> mMaps{};
    sead::PtrArray<PlacementMap> mPtrs{};
    PlacementActors* mPa;
    // s64 _28;
    sead::BufferedSafeString* _28;
    res::Handle mRes;
    Placement18* mP18;  // PlacementRailMgr
    // This is likely a PtrArray<>
    s32 _88;
    s32 _8c;
    void* _90;
};
KSYS_CHECK_SIZE_NX150(PlacementMapArray, 0x98);
/* NOT WORKING */
class PlacementMapMgr {
    /* NOT WORKING */

public:
    PlacementMapMgr(sead::Heap* heap, MapProperties* props, PlacementActors* pa, Placement18* p18);
    ~PlacementMapMgr() = default;

    bool isShrineOrDivineBeast() const { return mIsShrineOrDivineBeast; }

    void removeInnerData();
    void initForestRendererFiles();  // U
    // Needs mMapArray._28
    void loadStaticMaps_();
    // Needs mMapArray._28
    void parseStaticMaps_(sead::Heap* heap);
    void initStaticMaps(sead::Heap* heap);
    void updateMapArrayPtrsForPosition(int px, int pz);  // U
    void unloadMapsThatAreTooFar();
    void updateMapLoadStates();     // U
    void updateHkscLoadStatuses();  // U
    PlacementMap& getMap(u32 index);
    void updateNeedLoadDynMapCounts(int px, int pz);
    bool isStaticCompoundAddedAtPos(sead::Vector3f& pos, bool flag);
    // Needs RouteSpline which needs TextureSampler
    void* parseRoute(sead::Heap* heap, void* par2, RailRoute& railRoute);  // U
    void addPlacementRoutesToTeraScene(ksys::tera::System& tera);
    void removeAllRoutesFromScene(ksys::tera::System& tera);

    // private:
    sead::Buffer<PlacementMap> mMaps;
    MapProperties* mMapProps;
    s32 _18;
    s32 _1c;
    PlacementMapArray mMapArray;
    act::FarActorMerge* mFarActorMerge;
    s32 mNeedLoadDynMap;
    s32 mNeedLoadDynMapPhysics;
    bool mIsShrineOrDivineBeast;
    bool mIsShrine;
};

KSYS_CHECK_SIZE_NX150(PlacementMapMgr, 0xD0);

}  // namespace ksys::map

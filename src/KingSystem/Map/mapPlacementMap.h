#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadHeap.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMapMgr.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/System/Patrol.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class StaticCompound;
class StaticCompoundRigidBodyGroup;
}  // namespace ksys::phys

namespace ksys::map {

class Object;
class PlacementMapMgr;
class PlacementActors;
class Placement18;

class PlacementMap {
public:
    struct HkscRes {
    public:
        enum class Status : int {
            _0 = 0,
            _1 = 1,
            _2 = 2,  // Call cleanupHkscMaybe(), if ok, set to 3
            _3 = 3,
            _4 = 4,  // Call staticCompoundStuff, if ok, set to 5
            _5 = 5,
        };

        HkscRes() = default;
        ~HkscRes() = default;

        void cleanup();

        res::Handle mRes;
        Status mStatus;
    };
    KSYS_CHECK_SIZE_NX150(HkscRes, 0x58);

public:
    enum class InitStatus : int {
        None = 0,
        StaticLoaded = 1,
        DynamicLoadStarted = 2,
        DynamicLoaded = 3,
        _4 = 4,
        _5 = 5,  // x_9 takes initStatus from 4 to 5 in pmm->updateHkscLoadStatuesMaybe()
    };
    KSYS_CHECK_SIZE_NX150(InitStatus, 4);

    // Rename when better information is available
    enum class MapObjStatus : int {
        Loading = 0,
        Ready = 1,
        NotReady = 2,
    };

public:
    PlacementMap();
    ~PlacementMap();

    inline InitStatus initStatus() const { return mInitStatus; }
    inline void setInitStatus(InitStatus status) { mInitStatus = status; }

    inline bool staticMapLoaded() const { return mStaticMapLoaded; }

    inline int distanceToCurrentMapUnit() const { return mDistanceToCurrentMapUnit; }
    inline void setDistanceToCurrentMapUnit(int dist) { mDistanceToCurrentMapUnit = dist; }
    inline int dynamicGroupIdx() const { return mDynamicGroupIdx; }

    inline const sead::FixedSafeString<128>& folderAndFile() const { return mFolderAndFile; }
    inline const sead::FixedSafeString<128>& mubinPath() const { return mMubinPath; }

    inline const sead::SafeArray<HkscRes, 4>& res() const { return mRes; }
    inline void setResStatus(int index, HkscRes::Status status) { mRes[index].mStatus = status; }

    inline void initFromMgr(PlacementActors* pa, PlacementMapMgr* mgr, Placement18* p18) {
        mPa = pa;
        mMgr = mgr;
        mP18 = p18;
    }

    inline int numRoutes() const { return mNumRoutes; }
    inline void* route(int index) { return mRoutes[index]; }
    inline sead::Buffer<void*> routes() { return mRoutes; }

    bool isPosNearQuadrantCenter(float px, float py, int k);

    bool loadStaticMap_(bool load);
    void doLoadStaticMap_(bool load);

    bool parseStaticMap_(sead::Heap* heap, u8* data);
    void parseMap_(sead::Heap* heap, u8* data, int group, u32 idx);

    bool loadDynamicMap();

    MapObjStatus parseDynamicMap();

    void resetDynamic();
    void unload();
    void unloadStaticMubin();
    bool x_6();
    void x_5();
    int traverseStuff(sead::Vector3f* vec, PlacementActors* pa, int id);

    phys::StaticCompoundRigidBodyGroup* getFieldBodyGroup(int field_group_idx);
    void cleanupPhysics();
    bool loadStaticCompound(int hksc_idx, bool is_auto_gen_mu, bool req_arg_8);
    MapObjStatus x_2(int hksc_idx);
    void updateObjectCollisionAndId(int id, Object* obj);
    void unloadHksc(int hksc_idx);
    bool clearStaticCompoundActorId(int id);
    int x_1(int id);
    bool staticCompoundStuff(int sc_id, bool cleanup);
    bool addStaticCompoundToWorld(int hksc_idx);
    bool removeStaticCompoundFromWorld(int par1, int par2);
    bool isDynamicLoaded(const sead::Vector3f& pos);
    void setStaticCompoundInstanceEnabled(Object* obj, bool enabled);
    void x_9();

    void x_7(int idx, int unknown, s8 column, s8 row, const sead::SafeString& mubin_path,
             const sead::SafeString& folder_and_file, int map_id_maybe, bool skip_load_static_map);
    void clearDynamicObjReferences();

    int getStaticCompoundIdFromPosition(const sead::Vector3f& pos) const;
    int getStaticCompoundIdFromPosition(float x, float z) const;
    int getStaticCompoundIdFromPosition(const Object& object) const;

private:
    u8 _0;
    u8 mSkipLoadStaticMap;
    bool mStaticMapLoaded;
    bool mStaticMapParsed;
    u16 _04;
    s16 _06;
    sead::FixedSafeString<128> mMubinPath;
    sead::FixedSafeString<128> mFolderAndFile;
    u32 mIdx;
    sead::SafeArray<HkscRes, 4> mRes;
    res::Handle mStaticMubinRes;
    res::Handle mDynamicMubinRes;
    int mDynamicGroupIdx;
    int mParsedNumStaticObjs;
    int mNumStaticObjs;
    InitStatus mInitStatus;
    s8 mCol;
    s8 mRow;
    u16 _352;
    sead::Matrix34f mMat;
    int mDistanceToCurrentMapUnit;
    u32 _388;  // 388 check x_7() called ....
    u32 _38c;  // 38c ... from MapMgr::ctor (a8)
    PlacementActors* mPa;
    PlacementMapMgr* mMgr;
    Placement18* mP18;
    sead::Buffer<void*> mRoutes;
    int mNumRoutes;
    int gap_38c;
    sead::CriticalSection mCs;
};

KSYS_CHECK_SIZE_NX150(PlacementMap, 0x400);

}  // namespace ksys::map

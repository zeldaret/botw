
#include "KingSystem/Map/mapPlacementNavi.h"
#include "KingSystem/ActorSystem/actPlacementMapMgr.h"
#include "KingSystem/Map/mapPlacementMgr.h"

using namespace sead::literals;

namespace ksys::map {

PlacementNavi::PlacementNavi() : GameToolBase(&mController_48) {
    mPtrActor_40 = 0;
    _34.z = 1.0;
    _34.x = 0.0;
    _34.y = 0.0;
    _30 = _30 & 0xfffffff7;
}

PlacementNavi::~PlacementNavi() {}

const char* PlacementNavi::getName() {
    return "PlacmentNavi";
}
const char* PlacementNavi::getJpName() {
    return "OpenWorldシーンのナビゲータです";
}

void PlacementNavi::update() {}

void PlacementNavi::draw() {}

// NON_MATCHING: unimplemented
s32 PlacementNavi::calcInput() {
    return 0;
}

void PlacementNavi::m11_null(char* qstr, bool par3) {  // drawMapSectionGrid
    constexpr s32 cMapWidthX = 10;
    constexpr s32 cMapHeightZ = 8;

    if (par3 && mPtrActor_40 && PlacementMgr::instance()) {
        auto mgr = PlacementMgr::instance();
        for (s32 i = 0; i < cMapWidthX; ++i) {
            for (s32 j = 0; j < cMapHeightZ; ++j) {
                mgr->mPlacementMapMgr->getMap(i * cMapHeightZ + j);
                mgr->mPlacementMapMgr->getMap(i * cMapHeightZ + j);
                mgr->mPlacementMapMgr->getMap(i * cMapHeightZ + j);
                mgr->mPlacementMapMgr->getMap(i * cMapHeightZ + j);
                mgr->mPlacementMapMgr->getMap(i * cMapHeightZ + j);
            }
        }

        for (s32 i = 0; i <= cMapWidthX; i++) {
            sead::FormatFixedSafeString<32> c("%c", 'A' + (char)i);
        }
        for (s32 i = 0; i <= cMapHeightZ; i++) {
            sead::FormatFixedSafeString<32> c("%d", i + 1);
        }
        if (mgr->mPlacementMapMgr->get1c() >= mgr->mPlacementMapMgr->get18()) {
            for (int i = 0; i < mgr->mPlacementMapMgr->get1c() - mgr->mPlacementMapMgr->get18();
                 i++) {
                mgr->mPlacementMapMgr->getMap(mgr->mPlacementMapMgr->get18() + i);
                mgr->mPlacementMapMgr->getMap(mgr->mPlacementMapMgr->get18() + i);
            }
        }

        sead::Vector3f xz = {_34.x, 0.f, _34.z};
        f32 sq_len = xz.squaredLength();
        if (!sead::Mathf::isNan(sead::Mathf::sqrt(sq_len))) {
            sead::Mathf::sqrt(sq_len);
        }
    }
}
}  // namespace ksys::map

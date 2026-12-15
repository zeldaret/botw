
#include "KingSystem/Map/mapMapProperties.h"

namespace ksys::map {

bool MapProperties::isOpenWorld() {
    return this->getType() == 0;
}
void MapProperties::callGetMapType(sead::SafeString& str, int flag) {
    if (flag != 0) {
        return;
    }
    getMapType(str);
}

void MapProperties::getMubinPath(sead::BufferedSafeString& str, int flag) {
    sead::FixedSafeString<32> type;
    sead::FixedSafeString<32> suffix;
    callGetMapType(type, flag);
    getSuffix(suffix, flag);
    const char* map_type = type.cstr();
    const char* quad = suffix.cstr();
    suffix.cstr();  // Here to match code generation
    str.format("Map/%s/%s/%s.mubin", map_type, quad, suffix.getStringTop());
}

void MapProperties::getSuffix(sead::BufferedSafeString& str, int flag) {
    if (flag == 0) {
        str.copy("_DistanceView");
    }
}

int MapProperties::m9(int par) {
    return (par == 0) << 1;
}

void MapProperties::getSomeMatrix(sead::Matrix34f& mat, int flag) {
    if (!flag) {
        mat = sead::Matrix34<f32>::zero;
    }
}

int MapProperties::m11() {
    return 0;
}

bool MapProperties::getMubinPathForPos(sead::BufferedSafeString& str, int x, int z) {
    sead::FixedSafeString<32> type;
    sead::FixedSafeString<64> path;
    getMapType(type);
    if (getMapName(path, x, z)) {
        const char* map_type = type.cstr();
        path.cstr();
        str.format("Map/%s/%s.mubin", map_type, path.getStringTop());
        return true;
    }
    return false;
}

}  // namespace ksys::map

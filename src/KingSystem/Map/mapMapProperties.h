#pragma once

#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace ksys::map {
enum MapType {
    OpenWorld = 0,
    Indoor = 1,
    Dungeon = 2,
};

class MapProperties {
public:
    virtual MapType getType() = 0;                                              // 0x00 0
    virtual void getMapType(sead::SafeString& str) = 0;                         // 0x08 1
    virtual int getMapFileNameForPlayerPos(sead::BufferedSafeString& str) = 0;  // 0x10 2
    virtual bool getMapName(sead::BufferedSafeString& str, int x, int z) = 0;   // 0x18 3
    virtual void getMapSquareFromString(int* par2, int* par3) = 0;              // 0x20 4
    virtual bool isOpenWorld();                                                 // 0x28 5
    virtual void getMubinPath(sead::BufferedSafeString& str, int flag);         // 0x30 6
    virtual void callGetMapType(sead::SafeString& str, int flag);               // 0x38 7
    virtual void getSuffix(sead::BufferedSafeString& str, int flag);            // 0x40 8
    virtual int m9(int par2);                                                   // 0x48 9
    virtual void getSomeMatrix(sead::Matrix34f& mat, int flag);                 // 0x50 10
    virtual int m11();                                                          // 0x58 11

    bool getMubinPathForPos(sead::BufferedSafeString& str, int x, int z);
};

}  // namespace ksys::map

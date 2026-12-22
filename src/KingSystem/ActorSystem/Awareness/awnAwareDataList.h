
#pragma once

#include <container/seadObjArray.h>
#include "KingSystem/ActorSystem/Awareness/awnAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::awn {

// Should this be a subclass of sead::ObjArray
class AwareDataList {
public:
    AwareDataList();
    ~AwareDataList();

    void resetMaybe();
    bool allocBuffer(int count, sead::Heap* heap);
    void freeBuffer();
    void* at(int index);
    void add();
    void insert(s32 index, const AwarenessSource& item);

    AwarenessSource* findNext(int* par3);

    sead::ObjArray<AwarenessSource> mArray;
};

KSYS_CHECK_SIZE_NX150(AwareDataList, 0x20);

}  // namespace ksys::awn

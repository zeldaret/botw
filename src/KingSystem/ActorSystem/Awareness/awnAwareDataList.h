
#pragma once

#include <container/seadObjArray.h>
#include "KingSystem/ActorSystem/Awareness/awnAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class AwarenessInstance;
}

namespace ksys::awn {

class AwarenessFilter {
public:
    AwarenessFilter() = default;
    virtual ~AwarenessFilter();

    virtual bool isMatch(AwarenessSource* item) = 0;

    int _8 = -1;
    int _c;
    void* _10 = 0;
    void* _18 = 0;
    act::AwarenessInstance* mAwarenessInstance = 0;  // 20
};

// This is in the incorrect place
class IsNotTerrorSourceActorFilter : public AwarenessFilter {
public:
    IsNotTerrorSourceActorFilter() = default;
    virtual ~IsNotTerrorSourceActorFilter() = default;

    bool isMatch(AwarenessSource* item) override;
};
// This is in the incorrect place
class IsPressBreakByEnNpcActorFilter : public AwarenessFilter {
public:
    IsPressBreakByEnNpcActorFilter() = default;
    virtual ~IsPressBreakByEnNpcActorFilter() = default;

    bool isMatch(AwarenessSource* item) override;
};
// This is in the incorrect place
class IsEnemyOrAwarenessSearchTargetFilter : public AwarenessFilter {
public:
    IsEnemyOrAwarenessSearchTargetFilter() = default;
    virtual ~IsEnemyOrAwarenessSearchTargetFilter() = default;

    bool isMatch(AwarenessSource* item) override;
};

// Should this be a subclass of sead::ObjArray
class AwareDataList {
public:
    AwareDataList();
    ~AwareDataList();

    void resetMaybe();
    bool allocBuffer(int count, sead::Heap* heap);
    void freeBuffer();
    AwarenessSource* at(int index);
    void add();
    void insert(s32 index, const AwarenessSource& item);

    inline int size() const { return mArray.size(); }

    AwarenessSource* findNext(AwarenessFilter* filter);

    sead::ObjArray<AwarenessSource> mArray;
};

KSYS_CHECK_SIZE_NX150(AwareDataList, 0x20);

}  // namespace ksys::awn

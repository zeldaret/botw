#pragma once

#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class ExpHeap;
}  // namespace sead

namespace ksys::act {
class BaseProc;
}  // namespace ksys::act

namespace uking {

class ResidentActorMgr {
    SEAD_SINGLETON_DISPOSER(ResidentActorMgr)
    ResidentActorMgr();

public:
    void init(sead::Heap* heap);
    void loadByml();
    bool resIsReady() const;
    bool parseResource();
    void generateResidentActors(sead::Heap* heap);
    void finishLoadingResidentActors();
    bool allActorsLoaded() const;
    void sleepResidentActors();
    void wakeUpGameROMPlayer();
    bool hasLoadedResidentActors() const;
    ksys::act::BaseProc* getActorByName(const sead::SafeString& name) const;

private:
    static constexpr s32 MaxResidentActors = 40;

    sead::ExpHeap* mHeap = nullptr;
    sead::FixedPtrArray<ksys::act::BaseProc, MaxResidentActors> mActors;
    sead::FixedObjArray<ksys::act::BaseProcHandle, MaxResidentActors> mActorHandles;
    sead::FixedObjArray<ksys::act::BaseProcHandle, MaxResidentActors> mOnlyResActorHandles;
    ksys::res::Handle mResHandle;
};
KSYS_CHECK_SIZE_NX150(ResidentActorMgr, 0x988);

}  // namespace uking

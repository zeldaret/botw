#pragma once

#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include "KingSystem/Framework/frmBaseProcHandle.h"
#include "KingSystem/Resource/resResourceBinder.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class ExpHeap;
}  // namespace sead

namespace ksys::frm {
class BaseProc;
}  // namespace ksys::frm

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
    ksys::frm::BaseProc* getActorByName(const sead::SafeString& name) const;

private:
    static constexpr s32 MaxResidentActors = 40;

    sead::ExpHeap* mHeap = nullptr;
    sead::FixedPtrArray<ksys::frm::BaseProc, MaxResidentActors> mActors;
    sead::FixedObjArray<ksys::frm::BaseProcHandle, MaxResidentActors> mActorHandles;
    sead::FixedObjArray<ksys::frm::BaseProcHandle, MaxResidentActors> mOnlyResActorHandles;
    ksys::res::ResourceBinder mResHandle;
};
KSYS_CHECK_SIZE_NX150(ResidentActorMgr, 0x988);

}  // namespace uking

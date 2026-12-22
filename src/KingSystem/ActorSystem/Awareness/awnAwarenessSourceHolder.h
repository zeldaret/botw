
#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/awnAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::awn {

class AwarenessSourceHolderBase {
public:
    SEAD_RTTI_BASE(AwarenessSourceHolderBase)
public:
    AwarenessSourceHolderBase();
    virtual ~AwarenessSourceHolderBase();  // 2, 3, 0x10, 0x18

    virtual void getSourceFlags();                    // 4 0x20
    virtual void resetSourceForCalc(u64 par2);        // 5 0x28
    virtual void calcTerrorsAndEmitSource(u64 par2);  // 6 0x30
    virtual void resetSourceLevels();                 // 7 0x38
    virtual AwarenessSource* getSource() = 0;         // 8 0x40
    void* mList_8;                                    // AITerror?
};

class AwarenessSourceHolder : public AwarenessSourceHolderBase {
public:
    SEAD_RTTI_OVERRIDE(AwarenessSourceHolder, AwarenessSourceHolderBase)
public:
    AwarenessSourceHolder();
    virtual ~AwarenessSourceHolder();  // 3, 4 0x10, 0x18

    void resetSourceForCalc(u64 par) override;
    void calcTerrorsAndEmitSource(u64 par) override;
    AwarenessSource* getSource() override;  // 0x40

    bool init();
    void postCalcMaybe();

    void* thunks = 0;         // 0x10
    AwarenessSource mSource;  // 0x18
};

}  // namespace ksys::awn

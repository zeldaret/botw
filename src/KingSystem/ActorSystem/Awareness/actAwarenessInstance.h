#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjArray.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/awnAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/awnAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

#include "checkSize.h"

// namespace ksys::awn {
// class AwareDataList;
// }

namespace ksys::awn {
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

namespace ksys::awn {

class AwarenessSensor {
    SEAD_RTTI_BASE(AwarenessSensor)

public:
    AwarenessSensor() = default;
    virtual ~AwarenessSensor() = default;

    AwareDataList mAwareDataList;  // 8
    u8 _28[0x50 - 0x28];

    // 0x00 checkruntime
    // 0x08 getruntime
    // 0x10 dtor
    // 0x18 dtorDelete

    virtual bool getEffectiveParams(int* params) = 0;            // 0x20
    virtual bool getParams(int* params) = 0;                     // 0x28
    virtual bool setParams(int* params) = 0;                     // 0x30
    virtual bool initExtraBuffers(int count, sead::Heap* heap);  // 0x38
    virtual void freeExtraBuffers();                             // 0x40
    virtual void onReset();                                      // 0x48
    virtual bool hasPendingJobs();                               // 0x50
    virtual bool prepareForDelete();                             // 0x58
    virtual bool checkSource() = 0;                              // 0x60  check arguments
    virtual bool processJobResults();                            // 0x68
    virtual float getRange() = 0;                                // 0x70
    virtual int calcDetectionDelay(float par1, float par2);      // 0x78
    virtual u8* getAlertFlags();                                 // 0x80
    virtual void clearSources();                                 // 0x88
};

class AwarenessSightSensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessSightSensor, AwarenessSensor)

public:
    AwarenessSightSensor() = default;
    ~AwarenessSightSensor() = default;

    u8 _50[0xe0 - 0x50];

    u8* getAlertFlags() override;
};

class AwarenessHearingSensor : public AwarenessSensor {
public:
    AwarenessHearingSensor() = default;
    ~AwarenessHearingSensor() = default;

    u8 _50[0x70 - 0x50];
    u8* getAlertFlags() override;
};

class AwarenessTerrorSensor : public AwarenessSensor {
public:
    AwarenessTerrorSensor() = default;
    ~AwarenessTerrorSensor() = default;

    u8 _50[0x60 - 0x50];
    u8* getAlertFlags() override;
};

class AwarenessWorrySensor : public AwarenessSensor {
public:
    AwarenessWorrySensor() = default;
    ~AwarenessWorrySensor() = default;

    u8 _50[0x58 - 0x50];
    u8* getAlertFlags() override;
};

KSYS_CHECK_SIZE_NX150(AwarenessSensor, 0x50);
KSYS_CHECK_SIZE_NX150(AwarenessSightSensor, 0xe0);
KSYS_CHECK_SIZE_NX150(AwarenessHearingSensor, 0x70);
KSYS_CHECK_SIZE_NX150(AwarenessTerrorSensor, 0x60);
KSYS_CHECK_SIZE_NX150(AwarenessWorrySensor, 0x58);

// AwarenessInstance 0x8
// AwarenessSightSensor   (subclass) 0xe0
// AwarenessHearingSensor (subclass) 0x70
// AwarenessTerrorSensor  (subclass) 0x60
// AwarenessWorrySensor   (subclass) 0x58

}  // namespace ksys::awn

namespace ksys::act {

// FIXME
class AwarenessInstance {
public:
    AwarenessInstance();
    virtual ~AwarenessInstance();

    void calcForEvent();
    void calc();
    void calc2();

    awn::AwareDataList mAwareDataList;                     // 8
    u8 _28[0x260 - 0x28];                                  // 28
    awn::AwarenessSightSensor* mAwarenessSightSensor;      // 260
    awn::AwarenessHearingSensor* mAwarenessHearingSensor;  // 268
    awn::AwarenessTerrorSensor* mAwarenessTerrorSensor;    // 270
    awn::AwarenessWorrySensor* mAwarenessWorrySensor;      // 278
    u8 _280[0x300 - 0x280];                                // 280
    int _300;                                              // 300
    u8 _304[0x334 - 0x304];                                // 304
    s8 _334;                                               // 334
    u32 _338;                                              // 338

    void setSensorRangeScaleAll(float scale);
    void unlinkListNode(void* node);
    void enable();
    void disable();
};

KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);  // 832

}  // namespace ksys::act

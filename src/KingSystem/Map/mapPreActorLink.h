#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include "KingSystem/Map/mapMubinIter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::frm {
class BaseProcAccessor;
}  // namespace ksys::frm

namespace ksys::map {

class GenGroup;
class PreActor;
class Rail;

enum class MapLinkDefType {
    BasicSig = 0,
    AxisX = 1,
    AxisY = 2,
    AxisZ = 3,
    NAxisX = 4,
    NAxisY = 5,
    NAxisZ = 6,
    GimmickSuccess = 7,
    VelocityControl = 8,
    BasicSigOnOnly = 9,
    Remains = 10,
    DeadUp = 11,
    LifeZero = 12,
    Stable = 13,
    ChangeAtnSig = 14,
    Create = 15,
    Delete = 16,
    MtxCopyCreate = 17,
    Freeze = 18,
    ForbidAttention = 19,
    SyncLink = 20,
    CopyWaitRevival = 21,
    OffWaitRevival = 22,
    Recreate = 23,
    AreaCol = 24,
    SensorBlind = 25,
    ForSale = 26,
    ModelBind = 27,
    PlacementLOD = 28,
    DemoMember = 29,
    PhysSystemGroup = 30,
    StackLink = 31,
    FixedCs = 32,
    HingeCs = 33,
    LimitHingeCs = 34,
    SliderCs = 35,
    PulleyCs = 36,
    BAndSCs = 37,
    BAndSLimitAngYCs = 38,
    CogWheelCs = 39,
    RackAndPinionCs = 40,
    Reference = 41,
    Invalid = 42,
};

struct PreActorLink {
    ~PreActorLink() {}
    act::Actor* getLinkedActor() const;
    bool getLinkedActorWithAccessor(frm::BaseProcAccessor& accessor) const;
    const char* getDescription() const;
    static const char* getDescriptionForType(MapLinkDefType t);
    static MapLinkDefType getTypeForName(const sead::SafeString& name);
    static bool isSignalDrivenLinkTypeMaybe(MapLinkDefType t);
    static bool isPlacementLODOrForSaleLink(MapLinkDefType t);

    PreActor* other_obj = nullptr;
    MapLinkDefType type = MapLinkDefType::Invalid;
    MubinIter iter{};
};
KSYS_CHECK_SIZE_NX150(PreActorLink, 0x20);

struct PreActorLinkArray {
    bool checkLink(MapLinkDefType t, bool b);

    PreActorLink* findLinkWithType(MapLinkDefType type);
    PreActorLink* findLinkWithType_0(MapLinkDefType type);

    sead::Buffer<PreActorLink> links;
};
KSYS_CHECK_SIZE_NX150(PreActorLinkArray, 0x10);

class PreActorLinkData {
public:
    PreActorLinkData();

    void deleteArrays();
    void release(PreActor* obj, bool a1);
    bool allocLinksToSelf(s32 num_links, sead::Heap* heap);

    bool addTargetLinkAndReadParams(PreActor* src, PreActorLink* link, PreActor* dest);
    void spawnGenGroupActors(PreActor* obj);
    bool checkCreateLinkRevival() const;
    bool checkDeleteLinkRevival() const;

    PreActorLink* findLinkWithType(MapLinkDefType t);
    PreActorLink* findLinkWithType_0(MapLinkDefType t);

    void setGenGroup(GenGroup* group);

    bool checkCreateOrDeleteLinkRevival() const {
        return checkDeleteLinkRevival() || checkCreateLinkRevival();
    }

    PreActor* mCreateLinkSrcPreActor = nullptr;
    PreActor* mDeleteLinkSrcPreActor = nullptr;

    sead::Buffer<PreActor*> mObjects;
    PreActorLinkArray mLinksOther{};
    PreActorLinkArray mLinksCs{};
    PreActorLinkArray mLinksToSelf{};

    u32 field_50 = 0;
    bool field_54 = false;
    bool mAppearFade = false;
    bool mNoAutoDemoMember = false;
    bool field_57 = false;

    GenGroup* mGenGroup = nullptr;
    Rail* mRails = nullptr;
};
KSYS_CHECK_SIZE_NX150(PreActorLinkData, 0x68);

}  // namespace ksys::map

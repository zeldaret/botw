#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorAtk.h"
#include "KingSystem/ActorSystem/actCommonDamageStatus.h"
#include "KingSystem/ActorSystem/actDamageMgr.h"
#include "KingSystem/ActorSystem/actDropData.h"
#include "KingSystem/ActorSystem/actElementalCondition.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/ActorSystem/actMagneComponent.h"
#include "KingSystem/ActorSystem/actMessageReceiver.h"
#include "KingSystem/Resource/Actor/resResourceChemical.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

#define CLASS_SIZE_TEMPLATE                                                                        \
    template <int s>                                                                               \
    struct ClassSize;

#define CLASS_SIZE_IMPL(x) ClassSize<sizeof(x)> __ClassSize__;

CLASS_SIZE_TEMPLATE

namespace ksys::act {

bool hasTag(Actor* actor, u32 key);

class ActorContactCollector {
    SEAD_RTTI_BASE(ActorContactCollector)
public:
    ActorContactCollector() = default;
    virtual ~ActorContactCollector() = default;
};

}  // namespace ksys::act

namespace uking {
class PauseMgr {
public:
    SEAD_SINGLETON_DISPOSER(PauseMgr)
    PauseMgr() = default;
    virtual ~PauseMgr() = default;

public:
    bool testFlag(u32 flags);
};
}  // namespace uking

namespace uking::act {

class DropData;
class MagneComponent;
class CommonDamageStatus;
class DynamicActor;

class DynamicActorContactCollector : ksys::act::ActorContactCollector {
    // Size 0x48
    SEAD_RTTI_OVERRIDE(DynamicActorContactCollector, ActorContactCollector)
public:
    DynamicActorContactCollector(DynamicActor* ptr) {
        _38.clear();
        _28.clear();
        mActorBodyHitEntry_20 = 0;
        mPlayerOnGroundContactList_18 = 0;
        mActorSleepContactList_10 = 0;
        mActor_8 = ptr;
    }
    virtual ~DynamicActorContactCollector() = default;  // vt2 and vt3

    virtual void init();                        // vt4 0x20
    virtual void reset();                       // vt5 0x28
    virtual void free();                        // vt6 0x30
    virtual void onPreCalcJob();                // vt7 0x38
    virtual void update();                      // vt8 0x40
    virtual void clearBodyHitsAndReturnTrue();  // vt9 0x48
    virtual void clearBodyHits();               // vt10 0x50

    DynamicActor* mActor_8;
    void* mActorSleepContactList_10;      // class with virtual dtor (0x2d0)
    void* mPlayerOnGroundContactList_18;  // PlayerOnGroundContactList (base
                                          // ActorOnGroundContactList)(0x2d0)
    void* mActorBodyHitEntry_20;          // FixedSafeArray<ActorBodyHitEntry, 8>
                                          // base: Struct8Base (each 0xb0, total:0x590)
                                          // 0x10 bytes of other stuff
    sead::PtrArray<void*> _28;
    sead::PtrArray<void*> _38;
    // int _28;                              // length for _30
    // int _2c;                              // maybe max size
    // void* _30;                            // items
    // int _38;                              // length for _40
    // int _3c;                              // maybe max size (sead container?)
    // void* _40;                            // items
};

class ImpulseTerrorEmitter {
public:
    ImpulseTerrorEmitter() = default;
    virtual ~ImpulseTerrorEmitter() = default;

    virtual void init();                        // vt2 0x10
    virtual void updateTerrorLevelAndRadius();  // vt3 0x18
    virtual void finalize();                    // vt4 0x20
    virtual bool removeSensorBody();            // vt5 0x28
    virtual void updateRegistration();          // vt6 0x30
};

class RagdollHelper {
    // Size (0xd8)
public:
    RagdollHelper(DynamicActor* actor) : mActor(actor) {}
    ~RagdollHelper() = default;
    void getRagdollImpulseValuesMaybe(int* par);
    void startRagdollBlowFromDamage(int* par);
    float getRagdollImpulseTimeSecMaybe();
    void startRagdoll();
    void endRagdoll();
    void finalizeRagdollHelper();
    bool removeRagdollFromWorldAndResetLinks();
    bool initRagdollHelper(sead::Heap* heap);
    DynamicActor* mActor;  // 0x0
    void* _8 = 0;
    u8 _10[120];
    float _88 = 10.0;
    float _8c = 0.0;
    float _90 = 0.0;
    float _94 = 1.0;
    float _98 = 10.0;
    bool _9c = false;
    bool _9d;
    bool _9e;
    bool _9f;
    float _a0 = FLT_MAX;
    float _a4 = FLT_MAX;
    float _a8 = FLT_MAX;
    float _ac = -FLT_MAX;
    float _b0 = -FLT_MAX;
    float _b4 = -FLT_MAX;
    int _b8 = 0;
    int _bc = 4;
    int _c0 = -1;
    int _c4 = 0;
    int _c8 = -1;
    int _cc = -1;
    u16 _d0 = 0;
    bool _d2 = 0;
};

bool actorHasTgtBody();
bool hasAtkOrDamageParamMaybe(ksys::act::Actor* actor);
DropData* makeDropData(ksys::act::Actor* actor, sead::Heap* heap);
DamageMgr* makeDamageMgr(ksys::act::Actor* actor, sead::Heap* heap);

class DynamicActor : public ksys::act::Actor {
    explicit DynamicActor(const CreateArg& arg);
    virtual ~DynamicActor();

    SEAD_RTTI_OVERRIDE(DynamicActor, Actor)
public:
    bool constructActorAtk(sead::Heap* heap);
    bool initDropData(sead::Heap* heap);

    virtual void onPreDeleteStart_(PrepareArg&) override;
    virtual int getExtraHeapSize() override;

    void deleteDropData();

    void postSensorCalc();

    virtual float getFallHighestPosY();                         // 148
    virtual void clearElementState();                           // 149
    virtual void clearAllElementStates();                       // 150
    virtual bool hasElementState();                             // 151
    virtual bool hasAnyElementState();                          // 152
    virtual float getIceBreakDamageRatio();                     // 153
    virtual int isIceBreakableByAtk();                          // 154
    virtual int isElecCancelableByAtk();                        // 155
    virtual void initLife();                                    // 156
    virtual bool createDamageMgr(sead::Heap* heap);             // 157
    virtual void destroyDamageMgr();                            // 158
    virtual uking::act::CommonDamageStatus* getDamageStatus();  // 159
    virtual void calcDamage();                                  // 160
    virtual void updateMtxFromController();                     // 161
    virtual int isForceSmallRagdoll();                          // 162

    s32* getLife() override;  // { return &mLife; }
    Actor** getHeldState();
    ActorAtk* getAtk() override;
    void* getContactCollector();
    DamageMgr* getDamageMgr() override;
    MagneComponent* getMagneComponent();
    void* getDieInfo() override;
    Actor* getAttackerActor() override;
    DropData* getDropData() override;
    void getRagdollImpulseValuesMaybe2(int* par);
    void startRagdollBlowFromDamage(int* par);
    float getRagdollImpulseTimeSecMaybe();
    void setRagdollMode(bool flag);
    bool isDamageStatusUpdateSuspended() override;
    void onDeleteRequested_(DeleteReason reason) override;
    void onSleepRequested_(SleepWakeReason reason) override;
    void deleteRagdollHelper();
    void destroyActorAtk();

    IsSpecialJobTypeResult isSpecialJobType_(ksys::act::JobType type) override;
    bool startPreparingForPreDelete_() override;
    bool initContactCollector(sead::Heap* heap);
    static DynamicActor* construct(const CreateArg& arg, sead::Heap* heap);

    bool initRagdollHelper(sead::Heap* heap);
    Actor* getParentActor() override;

public:
    DamageMgr* mDamageMgr;  // 840
    int mLife;              // 848
    int _84c;
    ActorAtk* mActorAtk;                              // 850
    DynamicActorContactCollector* mContactCollector;  // 858 Incorrect type
    float mFallHeight_860;
    u8 _860[4];
    RagdollHelper* mRagdollHelper;  // 868
    Actor* mHeldState;              // 870 Correct type?
    sead::CriticalSection mCriticalSection_878;
    sead::FixedSafeString<4> mStr_8b8;
    u8 _8d0[96];
    sead::CriticalSection mCriticalSection_930;
    u8 _970[36];
    float _994;
    u8 _998[8];
    sead::CriticalSection mCriticalSection_9a0;
    ksys::act::BaseProcLink mBaseProcLink_9e0;
    sead::CriticalSection mCriticalSection_9f0;
    float _a30;
    u8 _a34[28];
    MagneComponent* mMagne;                       // a50
    ImpulseTerrorEmitter* mImpulseTerrorEmitter;  // _a58;
    DropData* mDropData;                          // a60;
    u8 _a68;
    u8 _a69;
    u8 _a6a[6];
    void* _a70;
    void* mDieInfo;  // a78 Incorrect Type (could be an enum?)
    ksys::act::BaseProcLink mBaseProcLink_a80;
    MessageReceiverSetParentActor mSetParent_a90;
    MessageReceiverUnsetParentActor mUnsetParent_ae0;
    MessageReceiverSetActorFlag mSetFlags_b18;
    MessageReceiverOnBoard mOnBoard_b50;
};

KSYS_CHECK_SIZE_NX150(DynamicActor, 0xb90);  // 2960

}  // namespace uking::act

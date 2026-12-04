#pragma once

// #include <framework/seadTask.h>
#include <heap/seadDisposer.h>
#include <mc/seadJob.h>
#include <mc/seadJobQueue.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Physics/System/physInstanceSet.h"

template <int s>
struct Wow;

namespace ksys {  // This does not belong here
void invokeUiPreDrawHook();
}  // namespace ksys

namespace ksys::eft {  // This does not belong here
class System {
public:
    static System* instance() { return sInstance; }

    void calcTimersAndParticleTimeStep();
    void calcEnvAndXLinkSystem();

    static System* sInstance;
};
}  // namespace ksys::eft

namespace gsys {  // This does not belong here

class SystemTask {
public:
    static inline void setMCMgr_Stubbed(void* ptr) { sInstance->_590 = ptr; }

    static SystemTask* instance() { return sInstance; }

    u8 _00[0x590];
    void* _590;
    u8 _598[0x110];

    static SystemTask* sInstance;
};
// Wow<sizeof(SystemTask)> wow2;              // 1704
KSYS_CHECK_SIZE_NX150(SystemTask, 0x6a8);  // 1704

}  // namespace gsys

namespace ksys::frm {

class MCMgr;
using MCMgr_Delegate = sead::Delegate<MCMgr>;
using MCMgr_Delegate1R = sead::Delegate1R<MCMgr, int, int>;

class MCJob : public sead::Job {
public:
    MCJob() = default;
    ~MCJob() = default;

    s64 _18;
    phys::InstanceSet* mInstanceSet;
    s16 _28;
    s16 _2a;
    int _2c;
    sead::FixedSafeString<64>* _30;
    u8 mFlag_38;
    u8 _39;
    u8 _3a;
    u8 _3b;
    int _3c;

    void invoke() {}
};
// Wow<sizeof(sead::Job)> wow1;  //
// Wow<sizeof(MCJob)> wow2;  // 64

KSYS_CHECK_SIZE_NX150(MCJob, 0x40);  // 64

class MCJobInvoker : public sead::Job {
public:
    MCJobInvoker(MCMgr_Delegate delegate) : mDelegate(delegate) {}
    ~MCJobInvoker() = default;

    MCMgr_Delegate mDelegate;

    void invoke() {}
};

class MCMgr {
    SEAD_SINGLETON_DISPOSER(MCMgr)

public:
    MCMgr() { _1be0 = 0; }

    virtual void calcFromGsysSystemTask(s32, void*);

    virtual ~MCMgr();

private:
    sead::FixedSizeJQ mJobQueue[18];  // _28

    MCJobInvoker mJobInvoker1 =
        MCJobInvoker(MCMgr_Delegate(this, &MCMgr::calcControllerAndUI));  // ba0
    MCJobInvoker mJobInvoker2 =
        MCJobInvoker(MCMgr_Delegate(this, &MCMgr::calcMessageDispatcher));  // b68

    sead::BitFlag<s32> mBits_bd8 = 0;
    int _bdc;

    sead::SafeArray<MCJob, 64> mJobs;  //_be0

    sead::Atomic<s32> _1be0 = 0;
    u32 _1be4[2] = {0, 0};

    MCMgr_Delegate1R mDelegate1R1;
    MCMgr_Delegate1R mDelegate1R2;
    MCMgr_Delegate1R mDelegate1R3;

    void init(sead::Heap* heap);

    void preCalc();
    void calc();
    void postCalc();
    void calcMessagDispatcher();

    int invoked2(int _a);
    int invoked3(int _a);
    int invoked4(int _a);
    void calcMessageDispatcher();
    void calcControllerAndUI();
};

// Wow<sizeof(sead::FixedSizeJQ)> wow3;  // 160
// Wow<sizeof(MCMgr)> wow3;  // 7248
// Wow<sizeof(sead::DelegateR<MCMgr, int>)> wow3;  // 7248

KSYS_CHECK_SIZE_NX150(MCMgr, 0x1c50);  // 7248

};  // namespace ksys::frm

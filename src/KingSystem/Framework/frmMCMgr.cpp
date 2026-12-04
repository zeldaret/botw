
#include "KingSystem/Framework/frmMCMgr.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Framework/frmWorkerSupportThreadMgr.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/HavokWorkerMgr.h"

namespace ksys::frm {

SEAD_SINGLETON_DISPOSER_IMPL(MCMgr);

MCMgr::~MCMgr() = default;

void MCMgr::init(sead::Heap* heap) {
    mJobQueue[0].initialize(0x25a, heap);
    mJobQueue[0].setGranularity(1);

    mJobQueue[1].initialize(0x4, heap);
    mJobQueue[1].setGranularity(1);

    mJobQueue[2].initialize(0x25a, heap);
    mJobQueue[2].setGranularity(1);

    mJobQueue[3].initialize(0x25a, heap);
    mJobQueue[3].setGranularity(1);

    mJobQueue[4].initialize(0x25a, heap);
    mJobQueue[4].setGranularity(1);

    mJobQueue[5].initialize(0x25a, heap);
    mJobQueue[5].setGranularity(1);

    mJobQueue[6].initialize(0x25a, heap);
    mJobQueue[6].setGranularity(1);

    mJobQueue[7].initialize(0x80, heap);
    mJobQueue[7].setGranularity(1);

    mJobQueue[8].initialize(0x80, heap);
    mJobQueue[8].setGranularity(1);

    mJobQueue[9].initialize(0x80, heap);
    mJobQueue[9].setGranularity(1);

    mJobQueue[10].initialize(0xb, heap);
    mJobQueue[10].setGranularity(1);

    mJobQueue[11].initialize(0x1, heap);
    mJobQueue[11].setGranularity(1);

    mJobQueue[12].initialize(0x1, heap);
    mJobQueue[12].setGranularity(1);

    mJobQueue[13].initialize(0x1, heap);
    mJobQueue[13].setGranularity(1);

    mJobQueue[14].initialize(0x1, heap);
    mJobQueue[14].setGranularity(1);

    mJobQueue[15].initialize(0x1, heap);
    mJobQueue[15].setGranularity(1);

    mJobQueue[16].initialize(0x1, heap);
    mJobQueue[16].setGranularity(1);

    mJobQueue[17].initialize(0x1, heap);
    mJobQueue[17].setGranularity(1);

    gsys::SystemTask::setMCMgr_Stubbed(this);
    mDelegate1R1.bind(this, &MCMgr::invoked2);
    mDelegate1R2.bind(this, &MCMgr::invoked3);
    mDelegate1R3.bind(this, &MCMgr::invoked4);
}

void MCMgr::preCalc() {
    if (mBits_bd8.isOnAll(0x14)) {
        HavokWorkerMgr::instance()->sync();
        act::BaseProcMgr::instance()->goIdle();
        auto base = act::BaseProcMgr::instance();
        base->setEnableExtraJobPush(true);
        mBits_bd8.reset(0x4);
        if (base->getEnableExtraJobPush() &&
            (mJobQueue[2].getNumJobs() != 0 || mJobQueue[3].getNumJobs() != 0 ||
             mJobQueue[4].getNumJobs() != 0)) {
            mBits_bd8.set(0x20);
        }
    }
}

void MCMgr::calc() {
    frm::WorkerSupportThreadMgr::instance()->waitForTask(3);
}
void MCMgr::postCalc() {
    frm::WorkerSupportThreadMgr::instance()->waitForTask(4);
}

int MCMgr::invoked2(int _a) {
    ksys::invokeUiPreDrawHook();
    return 1;
}
int MCMgr::invoked3(int _a) {
    if (eft::System::instance()) {
        eft::System::instance()->calcTimersAndParticleTimeStep();
        if (eft::System::instance()) {
            eft::System::instance()->calcEnvAndXLinkSystem();
        }
    }
    return 1;
}
int MCMgr::invoked4(int _a) {
    if (snd::SoundMgr::instance()) {
        snd::SoundMgr::instance()->calc2();
    }
    return 1;
}

void MCMgr::calcMessageDispatcher() {}
void MCMgr::calcControllerAndUI() {}

}  // namespace ksys::frm

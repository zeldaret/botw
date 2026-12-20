#include "Game/ResidentActorMgr.h"

#include <heap/seadExpHeap.h>
#include <resource/seadResource.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/Framework/frmActorInstParamPack.h"
#include "KingSystem/Framework/frmBaseProc.h"
#include "KingSystem/Framework/frmBaseProcMgr.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/System/GameConfig.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(ResidentActorMgr)

ResidentActorMgr::ResidentActorMgr() = default;

void ResidentActorMgr::init(sead::Heap* heap) {
    mHeap = sead::ExpHeap::create(0xa00000, "MemoryResidentActor", heap, sizeof(void*),
                                  sead::Heap::cHeapDirection_Forward, true);
    ksys::act::ActorCreator::instance()->setPlacementMgrHeap(mHeap);
}

void ResidentActorMgr::loadByml() {
    ksys::res::LoadRequest req;
    req.mRequester = "ResidentActorMgr";
    req._22 = true;
    req.mLoadCompressed = false;
    mResHandle.requestLoad("Actor/ResidentActors.byml", &req);
}

bool ResidentActorMgr::resIsReady() const {
    return mResHandle.isReadyOrNeedsParse();
}

bool ResidentActorMgr::parseResource() {
    return mResHandle.parseResource(nullptr);
}

void ResidentActorMgr::generateResidentActors(sead::Heap* heap) {
    auto* res = sead::DynamicCast<sead::DirectResource>(mResHandle.getResource());
    al::ByamlIter root(res->getRawData());
    const s32 size = root.getSize();
    for (s32 i = 0; i < size; ++i) {
        al::ByamlIter iter;
        al::ByamlIter scale_iter;
        if (!root.tryGetIterByIndex(&iter, i))
            continue;

        const char* actor_name = "";
        iter.tryGetStringByKey(&actor_name, "name");

        bool only_res = false;
        iter.tryGetBoolByKey(&only_res, "only_res");

        ksys::frm::ActorInstParamPack params;
        if (iter.tryGetIterByKey(&scale_iter, "scale")) {
            sead::Vector3f scale;
            if (scale_iter.tryGetFloatByKey(&scale.x, "x") &&
                scale_iter.tryGetFloatByKey(&scale.y, "y") &&
                scale_iter.tryGetFloatByKey(&scale.z, "z")) {
                params->addScale(scale);
            }
        }

        sead::Heap* actor_heap;
        ksys::frm::BaseProcHandle* handle;
        if (only_res) {
            handle = mOnlyResActorHandles.emplaceBack();
            actor_heap = heap;
        } else {
            actor_heap = mHeap;
            handle = mActorHandles.emplaceBack();
            params->addSystemBits();
        }

        params->addPosition({-1060.0f, 250.0f, 1830.0f});

        if (sead::SafeString("GameROMPlayer") == actor_name) {
            params->addMA(4);
        } else if (sead::SafeString("WakeBoardRope") == actor_name) {
            params->addScale({1.0f, 3.0f, 1.0f});
            params->addModelUser("WakeBoardPlayer");
        }

        ksys::act::ActorCreator::instance()->requestCreateActor(actor_name, actor_heap, handle,
                                                                &params, nullptr, 1);
    }
}

void ResidentActorMgr::finishLoadingResidentActors() {
    if (ksys::GameConfig::getInstance()->_419) {
        ksys::frm::BaseProcMgr::instance()->writeResidentActorsCsv(
            "%PROJECT_ROOT%/Log/BootupPatrol/resident_actors.csv");
    }

    for (auto& handle : mOnlyResActorHandles)
        handle.deleteProc();
    mOnlyResActorHandles.clear();

    for (auto it = mActorHandles.begin(), end = mActorHandles.end(); it != end; ++it) {
        if (auto* actor = sead::DynamicCast<ksys::act::Actor>(it->getProc())) {
            it->releaseProc();
            mActors.pushBack(actor);
        }
    }

    if (auto* player = uking::act::PlayerInfo::instance()->getPlayer())
        player->initResidentActors();
}

bool ResidentActorMgr::allActorsLoaded() const {
    for (s32 i = 0, n = mOnlyResActorHandles.size(); i < n; ++i) {
        if (!mOnlyResActorHandles[i]->isProcReady())
            return false;
    }
    for (s32 i = 0, n = mActorHandles.size(); i < n; ++i) {
        if (!mActorHandles[i]->isProcReady())
            return false;
    }
    return true;
}

void ResidentActorMgr::sleepResidentActors() {
    for (auto& actor : mActors)
        actor.sleep(ksys::frm::BaseProc::SleepWakeReason::Default);
}

void ResidentActorMgr::wakeUpGameROMPlayer() {
    for (auto it = mActors.begin(), end = mActors.end(); it != end; ++it) {
        const auto& name = it->getName();
        if (!it->getName().isEmpty() && sead::SafeString("GameROMPlayer") == name)
            it->wakeUp(ksys::frm::BaseProc::SleepWakeReason::Default);
    }
}

bool ResidentActorMgr::hasLoadedResidentActors() const {
    return !mActors.isEmpty();
}

ksys::frm::BaseProc* ResidentActorMgr::getActorByName(const sead::SafeString& name) const {
    for (auto it = mActors.begin(), end = mActors.end(); it != end; ++it) {
        if (name == it->getName())
            return &*it;
    }
    return nullptr;
}

}  // namespace uking

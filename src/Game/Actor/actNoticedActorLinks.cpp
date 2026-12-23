
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

#include <float.h>

namespace uking::act {

void NoticedActorLinks::clear() {
    for (auto& link : mLinks) {
        link.mBaseProcLink.reset();
        link.mFlags = 0;
        link.mSet = false;
    }
}

bool NoticedActorLinks::removeFlags(ksys::act::BaseProcLink& proc, u16 flag) {
    int k = 0;
    for (k = 0; k < 6; k++) {
        if (proc == mLinks[k].mBaseProcLink && mLinks[k].mFlags & flag) {
            break;
        }
    }
    if (k >= 6) {
        return false;
    }
    mLinks[k].mFlags &= ~flag;
    if (mLinks[k].mFlags == 0) {
        mLinks[k].mBaseProcLink.reset();
        mLinks[k].mSet = false;
    }
    return true;
}

// NON_MATCHING:
bool NoticedActorLinks::hasLinkWithFlags(ksys::act::BaseProcLink& proc, u16 flags, bool enabled) {
    if (enabled) {
        for (int i = 0; i < 6; i++) {
            if (mLinks[i].mBaseProcLink == proc && (mLinks[i].mFlags & flags) && mLinks[i].mSet) {
                return true;
            }
        }
    } else {
        for (int i = 0; i < 6; i++) {
            if (mLinks[i].mBaseProcLink == proc && (mLinks[i].mFlags & flags)) {
                return true;
            }
        }
    }
    return false;
}

void NoticedActorLinks::removeFlagsFromAll(u16 flag) {
    for (auto& link : mLinks) {
        link.mFlags &= ~flag;
        if (link.mFlags == 0) {
            link.mBaseProcLink.reset();
            link.mSet = false;
        }
    }
}

bool NoticedActorLinks::noneHasFlags(u16 flag) {
    for (auto& link : mLinks) {
        if (link.mBaseProcLink.hasProcInCalcState() && (link.mFlags & flag) != 0) {
            return false;
        }
    }
    return true;
}

// NON_MATCHING: variables funny business
void NoticedActorLinks::update() {
    u16* flags;
    u16 tmp;
    bool* set;
    int i = 0;
    while (i != 6) {
        set = &(mLinks[i].mSet);
        *set = false;
        auto proc = &mLinks[i].mBaseProcLink;
        if (proc->hasProcInCalcState() && (flags = &mLinks[i].mFlags, *flags & 0x6e)) {
            const ksys::res::GParamList* param = mActor->getParam()->getRes().mGParamList;
            auto enemy = (ksys::res::GParamListObjectEnemy*)param->getEnemy();
            float value = *enemy->mLostDist;
            if (!isActorWithinDistOfLink(value, mActor, *proc) &&
                !(tmp = *flags, *flags = tmp & 0xff91, tmp & 0xff91)) {
                proc->reset();
                *set = false;
            }
        }
        if (proc->hasProcInCalcState() && (flags = &mLinks[i].mFlags, *flags & 0x20)) {
            ksys::act::ActorLinkConstDataAccess access;
            ksys::act::acquireActor(proc, &access);
            if (!access.checkActorFlag2Prev(0x19) &&
                !(tmp = *flags, *flags = tmp & 0xffdf, tmp & 0xffdf)) {
                proc->reset();
                *set = false;
            }
        }
        i += 1;
    }
}

// NON_MATCHING: Loops
ksys::act::BaseProcLink* NoticedActorLinks::findNearestByFlags(u16 flags, sead::Vector3f& loc) {
    int i = 0;
    float dist = FLT_MAX;
    ksys::act::BaseProcLink* nearest = nullptr;
    while (i < 6) {
        auto proc = &mLinks[i].mBaseProcLink;
        bool ok = proc->hasProcInCalcState();
        if (ok && (mLinks[i].mFlags & flags) != 0) {
            ksys::act::ActorLinkConstDataAccess access;
            ksys::act::acquireActor(proc, &access);
            auto mtx = access.getActorMtx();
            float dx = loc.x - mtx.m[0][3];
            float dz = loc.z - mtx.m[2][3];
            float dist_to_pos = dx * dx + dz * dz;
            if (dist_to_pos <= dist) {
                nearest = proc;
                dist = dist_to_pos;
            }
        }
        i += 1;
    }
    if (nearest == nullptr) {
        nearest = &ksys::act::getDummyBaseProcLink();
    }
    return nearest;
}

bool NoticedActorLinks::add(ksys::act::BaseProcLink& proc, u16 flags) {
    int i = 0;
    while (i < 6) {
        if (mLinks[i].mBaseProcLink == proc && mLinks[i].mFlags != 0) {
            break;
        }
        i += 1;
    }
    if (i >= 6) {
        i = 0;
        while (i < 6) {
            if (mLinks[i].mBaseProcLink.hasProcInCalcState()) {
                break;
            }
            i += 1;
        }
    }
    if (i >= 6) {
        return false;
    }

    auto item = &mLinks[i];
    if (item->mBaseProcLink != proc) {
        item->mBaseProcLink = proc;
        item->mFlags = flags;
        item->mSet = true;
        return 1;
    }
    if (item->mFlags & flags) {
        return 1;
    }
    item->mSet = true;
    item->mFlags |= flags;
    return true;
}

}  // namespace uking::act

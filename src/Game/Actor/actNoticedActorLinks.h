
#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;

bool isActorWithinDistOfLink(float value, Actor* actor, BaseProcLink& link);
}  // namespace ksys::act

namespace uking::act {

struct NoticedActorLink {
    ksys::act::BaseProcLink mBaseProcLink;  // 0x0
    u16 mFlags;                             // 0x10
    bool mSet;                              // 0x12
    u8 _13;                                 // 0x13
    int _14;                                // 0x14

    inline bool hasFlags(u16 flags) const {
        return mBaseProcLink.hasProcInCalcState() && (mFlags & flags) != 0;
    }
};

class NoticedActorLinks {
public:
    ksys::act::Actor* mActor;
    sead::SafeArray<NoticedActorLink, 6> mLinks;

    void clear();
    bool removeFlags(ksys::act::BaseProcLink& link, u16 flag);
    bool hasLinkWithFlags(ksys::act::BaseProcLink& link, u16 flag, bool enabled);
    void removeFlagsFromAll(u16 flag);
    bool noneHasFlags(u16 flag);
    void update();
    ksys::act::BaseProcLink* findNearestByFlags(u16 flags, sead::Vector3f& pos);
    bool add(ksys::act::BaseProcLink& proc, u16 flags);

    class Iterator {
    public:
        Iterator(sead::SafeArray<NoticedActorLink, 6>* links, u32 flags)
            : Iterator(links, flags, 0) {
            while (true) {
                if ((*mLinks)[mIndex].hasFlags(mFlags))
                    return;
                if (!hasNext())
                    break;
                *this = next();
            }
            mIndex = -1;
        }

        Iterator(sead::SafeArray<NoticedActorLink, 6>* links, u32 flags, s32 index)
            : mLinks(links), mFlags(flags), mIndex(index) {}

        Iterator& operator++() {
            while (++mIndex < mLinks->size()) {
                if ((*mLinks)(mIndex).hasFlags(mFlags))
                    return *this;
            }
            mIndex = -1;
            return *this;
        }

        NoticedActorLink& operator*() const { return (*mLinks)[mIndex]; }
        NoticedActorLink* operator->() const { return &**this; }
        bool operator==(const Iterator& other) const { return mIndex == other.mIndex; }
        bool operator!=(const Iterator& other) const { return mIndex != other.mIndex; }

    private:
        bool hasNext() const { return mIndex + 1 < mLinks->size(); }
        Iterator next() const { return {mLinks, mFlags, mIndex + 1}; }

        sead::SafeArray<NoticedActorLink, 6>* mLinks;
        u32 mFlags;
        s32 mIndex;
    };

    inline NoticedActorLinks::Iterator begin(u32 flags) { return {&mLinks, flags}; }

    inline NoticedActorLinks::Iterator end() { return {&mLinks, 0, -1}; }
};

}  // namespace uking::act


#pragma once

#include <basis/seadTypes.h>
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
};

class NoticedActorLinks {
public:
    ksys::act::Actor* mActor;
    NoticedActorLink mLinks[6];

    void clear();
    bool removeFlags(ksys::act::BaseProcLink& link, u16 flag);
    bool hasLinkWithFlags(ksys::act::BaseProcLink& link, u16 flag, bool enabled);
    void removeFlagsFromAll(u16 flag);
    bool noneHasFlags(u16 flag);
    void update();
    ksys::act::BaseProcLink* findNearestByFlags(u16 flags, sead::Vector3f& pos);
    bool add(ksys::act::BaseProcLink& proc, u16 flags);
};

}  // namespace uking::act


#pragma once

#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/awnAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {
class NoticedActorLinks;
}  // namespace uking::act

namespace ksys::act {
class AwarenessInstance;
class Actor;
}  // namespace ksys::act

namespace ksys::awn {
class AwarenessFilter {  // size 0x28
public:
    AwarenessFilter() = default;
    virtual ~AwarenessFilter();

    virtual bool isMatch(AwarenessSource* item) = 0;

    int _8 = -1;                                     // 8
    int _c;                                          // c
    void* _10 = nullptr;                             // 10
    void* _18 = nullptr;                             // 18
    act::AwarenessInstance* mAwarenessInstance = 0;  // 20
};

class IsNotTerrorSourceActorFilter : public AwarenessFilter {
public:
    IsNotTerrorSourceActorFilter() = default;
    virtual ~IsNotTerrorSourceActorFilter() = default;

    bool isMatch(AwarenessSource* item) override;
};

class IsPressBreakByEnNpcActorFilter : public AwarenessFilter {
public:
    IsPressBreakByEnNpcActorFilter() = default;
    virtual ~IsPressBreakByEnNpcActorFilter() = default;

    bool isMatch(AwarenessSource* item) override;
};

class IsEnemyOrAwarenessSearchTargetFilter : public AwarenessFilter {
public:
    IsEnemyOrAwarenessSearchTargetFilter() = default;
    virtual ~IsEnemyOrAwarenessSearchTargetFilter() = default;

    bool isMatch(AwarenessSource* item) override;
};

class IsEnemySearchTargetFilter : public AwarenessFilter {
public:
    IsEnemySearchTargetFilter() = default;
    virtual ~IsEnemySearchTargetFilter() = default;

    bool isMatch(AwarenessSource* item) override;

    ksys::act::BaseProc* mBaseProc;          // 28 (actor base)
    u8 mFlags = 0;                           // 30
    u8 _31[0x38 - 0x31];                     // 31
    ksys::act::BaseProcLink* mBaseProcLink;  // 38
};

class IsSameActorLinkAsFilterTargetFilter : public AwarenessFilter {
public:
    IsSameActorLinkAsFilterTargetFilter() = default;
    virtual ~IsSameActorLinkAsFilterTargetFilter() = default;

    bool isMatch(AwarenessSource* item) override;
    ksys::act::BaseProcLink mBaseProcLink{};
};

class IsFlaggedEnemyActorFilter : public AwarenessFilter {
public:
    IsFlaggedEnemyActorFilter() = default;
    virtual ~IsFlaggedEnemyActorFilter() = default;

    bool isMatch(AwarenessSource* item) override;
    uking::act::NoticedActorLinks* mNoticedActorLinks{};
};

class IsNpcActorWithOptionalFlagsFilter : public AwarenessFilter {
public:
    IsNpcActorWithOptionalFlagsFilter() = default;
    virtual ~IsNpcActorWithOptionalFlagsFilter() = default;

    bool isMatch(AwarenessSource* item) override;
};

class IsEnemyRaceSearchTargetFilter : public AwarenessFilter {
public:
    IsEnemyRaceSearchTargetFilter(ksys::act::Actor* actor) : mActor(actor) {}
    virtual ~IsEnemyRaceSearchTargetFilter() = default;

    bool isMatch(AwarenessSource* item) override;
    ksys::act::Actor* mActor;
    bool _38 = 0;
};

class IsPlayerOrWolfLinkActorFilter : public AwarenessFilter {
public:
    IsPlayerOrWolfLinkActorFilter(ksys::act::BaseProc* actor = 0) : mBaseProc(actor) {}
    virtual ~IsPlayerOrWolfLinkActorFilter() = default;

    bool isMatch(AwarenessSource* item) override;
    ksys::act::BaseProc* mBaseProc;
};

class IsActorStasisFlagSetFilter : public AwarenessFilter {
public:
    IsActorStasisFlagSetFilter() = default;
    virtual ~IsActorStasisFlagSetFilter() = default;

    bool isMatch(AwarenessSource* item) override;
};

}  // namespace ksys::awn

#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Framework/frmBaseProc.h"
#include "KingSystem/Framework/frmBaseProcAccessor.h"
#include "KingSystem/Framework/frmBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
struct MesTransceiverId;
}  // namespace ksys

namespace ksys::map {
class PreActor;
class PreActorLinkData;
}  // namespace ksys::map

namespace ksys::res {
class GParamList;
class Shop;
}  // namespace ksys::res

namespace ksys::act {

class Actor;

/// Provides read-only access to actor data for safe, multi-threaded access.
class ActorLinkConstDataAccess : public frm::BaseProcAccessor {
public:
    ActorLinkConstDataAccess() = default;
    explicit ActorLinkConstDataAccess(frm::BaseProc* proc) : frm::BaseProcAccessor(proc) {}

    bool acquireActor(const frm::BaseProcAccessor& other);

    bool hasProc() const { return frm::BaseProcAccessor::hasProc(); }

    /// Checks whether the acquired BaseProc is `proc`.
    bool hasProc(frm::BaseProc* proc) const;

    /// Checks whether the acquired BaseProc and the BaseProcLink's actor are the same
    /// by comparing the IDs.
    bool hasProc(const frm::BaseProcLink& link) const;

    template <typename T>
    bool isDerivedFrom() const {
        return sead::IsDerivedFrom<T>(mProc);
    }

    const MesTransceiverId* getMessageTransceiverId() const;
    const sead::Matrix34f& getActorMtx();

    bool linkAcquire(frm::BaseProcLink* link) const;
    bool linkAcquireImmediately(frm::BaseProcLink* link) const;

    void debugLog(s32, const sead::SafeString& method_name) const;

    bool isPlayerProfile() const;
    bool isWeaponProfile() const;
    bool isNPCProfile() const;
    bool isEnemyProfile() const;

    const sead::SafeString& getProfile() const;
    const sead::SafeString& getName() const;

    const sead::SafeString& getLiftType() const;
    bool isDisableFreezeLift() const;
    bool isDisableBurnLift() const;

    bool hasTag(const char* tag) const;
    bool hasTag(u32 tag) const;
    const char* getUniqueName() const;
    u32 getId() const;
    bool acquireConnectedCalcParent(frm::BaseProcAccessor* accessor) const;
    bool acquireConnectedCalcChild(frm::BaseProcAccessor* accessor) const;
    bool hasConnectedCalcParent() const;
    bool checkFlag2B() const;

    bool deleteLater(frm::BaseProc::DeleteReason reason) const;
    bool fadeoutDelete(frm::BaseProc::DeleteReason reason) const;
    bool sleep(frm::BaseProc::SleepWakeReason reason) const;
    bool wakeUp(frm::BaseProc::SleepWakeReason reason) const;
    bool setProperties(int x, const sead::Matrix34f& mtx, const sead::Vector3f& vel,
                       const sead::Vector3f& ang_vel, const sead::Vector3f& scale,
                       bool is_life_infinite, int i, int life) const;
    bool setProperties(const sead::Matrix34f& mtx, const sead::Vector3f& vel,
                       const sead::Vector3f& ang_vel, const sead::Vector3f& scale,
                       bool is_life_infinite, int i, int life) const;
    bool isStateSleep() const;
    bool isStateCalc() const;
    bool isDeletedOrDeleting() const;

    res::GParamList* getGParamList() const;
    res::Shop* getShopData() const;

    const sead::SafeString& getAttackSpHitActor() const;
    const sead::SafeString& getAttackSpHitTag() const;
    const sead::SafeString& getAttackWeakHitTag() const;
    f32 getAttackSpHitRatio() const;
    s32 getAttackPower() const;

    bool checkLinkTagActivated(bool a, bool b);
    map::PreActorLinkData* getPreActorLinkData() const;
    map::PreActor* getMapObject() const;

    s32 getEnemyRank() const;

    bool getSameGroupActorName(sead::SafeString* name) const;

    bool checkFlag18() const;
    bool isPlayerTheConnectedParent() const;

    const sead::Vector3f& getAttentionPos() const;

    void setThisActorAsParent(frm::BaseProc* child, bool delete_parent_on_delete);
    void setThisActorAsChild(frm::BaseProc* parent, bool delete_child_on_delete);

    bool isAttClientEnabled(const sead::SafeString& client) const;

    bool isFlyingBalloon() const;
    u32 getBalloonHungActorBaseProcID() const;

    bool checkFlag25() const;

    f32 getHorseMoveRadius() const;
    f32 getHorseAvoidOffset() const;
    bool horseTargetedIsCircularMoveAlways() const;

private:
    Actor* getActor() const;

    u8 _10 = 0;
};
KSYS_CHECK_SIZE_NX150(ActorLinkConstDataAccess, 0x18);

inline bool acquireActor(frm::BaseProcLink* link, ActorLinkConstDataAccess* accessor) {
    return link->getProcInContext([accessor](frm::BaseProc* proc, bool valid) {
        if (!proc) {
            if (!valid)
                accessor->acquire(nullptr);
            return false;
        }
        return accessor->acquire(sead::DynamicCast<Actor>(proc));
    });
}

}  // namespace ksys::act


#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MagneComponent {
    // size 0x18
public:
    SEAD_RTTI_BASE(MagneComponent)
    MagneComponent() = default;

    virtual int isMagneGrabbed();            // vt2 0x10
    virtual void setMagneEnabled(int par2);  // vt3 0x18
    virtual bool isMagneEnabled();           // vt4 0x20
    virtual void init(int par2);             // vt5 0x28
    virtual void updateMagneGrabState();
    virtual void calcMagneGrab();
    virtual void updateMagneConnectEffectMtx();

    virtual bool isMagneGrabBlockedByContact();
    virtual void getMagneGrabPos(sead::Vector3f& pos, int par3);
    virtual void setUpGrabbedTarget();
    virtual void requestCancelMagneGrab();
    virtual void cancelMagneGrabIfTarget_1();
    virtual void cancelMagneGrabIfTarget_0();
    virtual bool hasMetalBody();
    virtual bool isPlayerStandingOnActor();

    void cancelMagneGrabIfTarget();

    virtual ~MagneComponent() = default;
};

}  // namespace uking::act
